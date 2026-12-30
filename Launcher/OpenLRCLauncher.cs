using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Reflection;
using System.Security.Cryptography;
using System.Text;
using System.Threading;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Automation;

[assembly: AssemblyTitle("OpenLRC Launcher")]
[assembly: AssemblyProduct("OpenLRC")]
[assembly: AssemblyVersion("2.3.0.0")]
[assembly: AssemblyFileVersion("2.3.0.0")]

namespace OpenLRC
{
    static class Theme
    {
        public static readonly Color Night = Color.FromRgb(0x10, 0x14, 0x19);
        public static readonly Color Text = Color.FromRgb(0xF2, 0xF5, 0xF8);
        static readonly Uri Base = new Uri("pack://application:,,,/");
        public static readonly FontFamily Display = new FontFamily(Base, "./Fonts/#Oxanium, Segoe UI");
        public static readonly FontFamily Body = new FontFamily(Base, "./Fonts/#Exo 2, Segoe UI");

        public static SolidColorBrush Brush(Color c, double alpha = 1.0)
        {
            var brush = new SolidColorBrush(Color.FromArgb((byte)(alpha * 255), c.R, c.G, c.B));
            brush.Freeze();
            return brush;
        }
    }

    // One keyboard stop per option. Both pointer arrows and the value
    // button go through the same change callback as the keyboard.
    sealed class OptionRow
    {
        readonly Button previous, next;
        readonly TextBlock label;
        readonly Func<string> labelText, valueText;
        readonly Func<bool> canChange;
        readonly Action<int> change;
        public readonly Button Value;

        public OptionRow(FrameworkElement root, int index, Func<string> title, Func<string> text,
                         Action<int> step, Func<bool> enabled)
        {
            labelText = title;
            valueText = text;
            change = step;
            canChange = enabled;
            label = (TextBlock)root.FindName("Label");
            previous = (Button)root.FindName("Previous");
            next = (Button)root.FindName("Next");
            Value = (Button)root.FindName("Value");
            Value.TabIndex = index;
            previous.Click += (s, e) => Step(-1);
            next.Click += (s, e) => Step(1);
            Value.Click += (s, e) => Step(1);
        }

        public void Step(int direction)
        {
            if (!Value.IsEnabled) return;
            Value.Focus();
            change(direction);
        }

        public void Refresh()
        {
            label.Text = labelText();
            Value.Content = valueText();
            AutomationProperties.SetName(Value, label.Text + ", " + Value.Content);
            AutomationProperties.SetName(previous, label.Text + " −");
            AutomationProperties.SetName(next, label.Text + " +");
            Value.IsEnabled = canChange == null || canChange();
            previous.Visibility = next.Visibility = Value.IsEnabled ? Visibility.Visible : Visibility.Hidden;
        }
    }

    sealed class LauncherWindow : Window
    {
        const string Repository = "https://github.com/qparkio/OpenLRC";
        readonly string gameDir;
        readonly GameSettings settings;
        readonly List<OptionRow> rows = new List<OptionRow>();
        readonly List<int> previousValues = new List<int>();
        readonly Grid view, home, drawer;
        readonly RainScene rain = new RainScene();
        readonly Button motion, play, openSettings, russian, english, videoTab, soundTab;
        bool paused = !SystemParameters.ClientAreaAnimation;
        bool soundPage, launching;

        bool Ru { get { return settings.Russian; } }
        string T(string ru, string en) { return Ru ? ru : en; }

        // Launcher.xaml is an embedded WPF visual tree. The launcher remains
        // a single executable, without a separate markup compilation step.
        TElement Part<TElement>(string name) where TElement : FrameworkElement
        {
            return (TElement)view.FindName(name);
        }

        Button Bind(string name, Action action)
        {
            var button = Part<Button>(name);
            button.Click += (s, e) => action();
            return button;
        }

        void SetText(string id, string text)
        {
            var label = Part<TextBlock>(id);
            label.Text = text;
            label.Visibility = text.Length > 0 ? Visibility.Visible : Visibility.Collapsed;
        }

        void SetHint(string name, string text)
        {
            var button = Part<Button>(name);
            if (button.Content is string) button.ToolTip = text;
            AutomationProperties.SetName(button, text);
        }

        public LauncherWindow(string dir)
        {
            gameDir = dir;
            settings = new GameSettings(dir);
            Title = "OpenLRC";
            WindowStyle = WindowStyle.None;
            ResizeMode = ResizeMode.CanMinimize;
            WindowStartupLocation = WindowStartupLocation.CenterScreen;
            Background = Theme.Brush(Theme.Night);
            UseLayoutRounding = true;
            FontFamily = Theme.Body;
            FontWeight = FontWeights.SemiBold;
            Foreground = Theme.Brush(Theme.Text);
            TextOptions.SetTextFormattingMode(this, TextFormattingMode.Ideal);
            var assembly = Assembly.GetExecutingAssembly();
            using (var stream = assembly.GetManifestResourceStream("OpenLRC.Launcher.xaml"))
                view = (Grid)System.Windows.Markup.XamlReader.Load(stream);
            Part<Grid>("Artwork").Children.Add(rain);
            // Fit the desktop work area, including at increased Windows DPI.
            var area = SystemParameters.WorkArea;
            double scale = Math.Min(1.0, Math.Min(area.Width / view.Width, area.Height / view.Height));
            Width = view.Width * scale;
            Height = view.Height * scale;
            Content = new Viewbox { Child = view, Stretch = Stretch.Uniform };

            home = Part<Grid>("Home");
            drawer = Part<Grid>("Drawer");
            motion = Bind("Motion", () => { paused = !paused; RefreshMotion(); });
            play = Bind("Play", Launch);
            openSettings = Bind("Settings", () => ShowSettings(true));
            Bind("GitHub", CheckUpdates);
            Bind("Dismiss", () => ShowSettings(false));
            Bind("Done", Apply);
            Bind("Folder", OpenSaves);
            Bind("DefaultValues", Defaults);
            Bind("Minimize", () => WindowState = WindowState.Minimized);
            Bind("Exit", Close);
            russian = Bind("Russian", () => SetLanguage(true));
            english = Bind("English", () => SetLanguage(false));
            videoTab = Bind("VideoTab", () => SelectPage(false));
            soundTab = Bind("SoundTab", () => SelectPage(true));
            Part<TextBlock>("Version").FontFamily = Theme.Display;
            Part<Grid>("Scene").MouseLeftButtonDown += DragHeader;
            Part<Grid>("DrawerHeader").MouseLeftButtonDown += DragHeader;
            Part<Border>("Scrim").MouseLeftButtonDown += (s, e) => { e.Handled = true; ShowSettings(false); };
            foreach (var option in settings.Options) AddOption(option);
            PreviewKeyDown += OnKey;
            Loaded += (s, e) => { play.Focus(); RefreshMotion(); };
            StateChanged += (s, e) => RefreshMotion();
            IsVisibleChanged += (s, e) => RefreshMotion();
            Closed += (s, e) => rain.SetRunning(false);
            RefreshAll();
            if (settings.ResolutionAdjusted)
                Notice(T("Для прежнего разрешения нет шрифтов. Выбрано ", "Fonts missing for the previous resolution. Selected ")
                    + settings.Resolution.Replace(" x ", " × "));
        }

        void DragHeader(object sender, MouseButtonEventArgs e)
        {
            if (e.ButtonState == MouseButtonState.Pressed && Mouse.LeftButton == MouseButtonState.Pressed)
                DragMove();
        }

        void ShowSettings(bool visible)
        {
            if (visible)
            {
                previousValues.Clear();
                foreach (var option in settings.Options) previousValues.Add(option.Current);
                Notice("");
                SetText("SavedNote", "");
            }
            else
            {
                for (int i = 0; i < previousValues.Count; i++) settings.Options[i].Current = previousValues[i];
            }
            home.IsEnabled = !visible;
            drawer.Visibility = visible ? Visibility.Visible : Visibility.Collapsed;
            RefreshMotion();
            if (visible) SelectPage(false);
            else openSettings.Focus();
        }

        void SelectPage(bool sound)
        {
            soundPage = sound;
            videoTab.Tag = sound ? null : "selected";
            soundTab.Tag = sound ? "selected" : null;
            Part<StackPanel>("VideoOptions").Visibility = sound ? Visibility.Collapsed : Visibility.Visible;
            Part<StackPanel>("SoundOptions").Visibility = sound ? Visibility.Visible : Visibility.Collapsed;
            RefreshOptions();
            int first = settings.Options.FindIndex(o => (o.Section == "sound") == sound);
            rows[first].Value.Focus();
        }

        void RefreshMotion()
        {
            motion.Content = paused ? "\uE768" : "\uE769";
            SetHint("Motion", paused ? T("Включить анимацию фона", "Resume background animation")
                                     : T("Приостановить анимацию фона", "Pause background animation"));
            rain.SetRunning(!paused && IsVisible && IsLoaded && WindowState != WindowState.Minimized &&
                              drawer.Visibility != Visibility.Visible);
        }

        void SetLanguage(bool ru)
        {
            settings.Russian = ru;
            Notice("");
            RefreshAll();
            if (!drawer.IsVisible) play.Focus();
        }

        void AddOption(Option option)
        {
            var template = (DataTemplate)view.FindResource("Option");
            var root = (FrameworkElement)template.LoadContent();
            bool sound = option.Section == "sound";
            Part<StackPanel>(sound ? "SoundOptions" : "VideoOptions").Children.Add(root);
            rows.Add(new OptionRow(root, rows.Count + 3, () => T(option.Ru, option.En),
                () => (Ru ? option.Russian : option.English)[option.Current].Replace(" x ", " × "),
                d => {
                    option.Current = (option.Current + d + option.Values.Length) % option.Values.Length;
                    RefreshOptions();
                },
                () => !sound || option.Key == "sound_enable" || settings.SoundEnabled));
        }

        void RefreshOptions()
        {
            foreach (OptionRow row in rows) row.Refresh();
        }

        void Defaults()
        {
            foreach (var option in settings.Options)
                if ((option.Section == "sound") == soundPage) option.Current = option.Default;
            RefreshOptions();
            SetText("SavedNote", "");
        }

        void RefreshAll()
        {
            russian.Tag = Ru ? "selected" : null;
            english.Tag = Ru ? null : "selected";
            SetText("SettingsLabel", T("Настройки", "Settings"));
            SetText("SettingsHeader", T("Настройки", "Settings"));
            SetText("PlayLabel", T("ИГРАТЬ", "PLAY"));
            SetText("Updates", T("Проверить обновления", "Check for updates"));
            SetText("FolderLabel", T("Папка сохранений", "Save folder"));
            SetText("ProductVersion", Part<TextBlock>("Version").Text);
            videoTab.Content = T("Видео", "Video");
            soundTab.Content = T("Звук", "Audio");
            Part<Button>("DefaultValues").Content = T("По умолчанию", "Defaults");
            Part<Button>("Done").Content = T("Сохранить", "Save");
            SetHint("Play", T("Играть", "Play"));
            SetHint("GitHub", T("Проверить обновления на GitHub", "Check for updates on GitHub"));
            SetHint("Minimize", T("Свернуть", "Minimize"));
            SetHint("Exit", T("Выход", "Exit"));
            SetHint("Dismiss", T("Отменить изменения", "Cancel changes"));
            SetHint("Settings", T("Настройки", "Settings"));
            SetHint("Folder", T("Папка сохранений", "Save folder"));
            RefreshOptions();
            RefreshMotion();
        }

        void Notice(string text)
        {
            SetText("Notice", text);
            Part<Border>("ErrorPanel").Visibility = text.Length == 0 ? Visibility.Collapsed : Visibility.Visible;
        }

        internal static string UpdatesUrl(string revision)
        {
            // The browser handles the comparison, no background requests or downloads.
            return Repository + (revision.Length == 40 ? "/compare/" + revision + "...main" : "/commits/main/");
        }

        void CheckUpdates()
        {
            try { Process.Start(new ProcessStartInfo(UpdatesUrl(Build.Revision)) { UseShellExecute = true }); }
            catch (Exception) { Notice(T("Не удалось открыть GitHub в браузере.", "Could not open GitHub in your browser.")); }
        }

        void OpenSaves()
        {
            try
            {
                string dir = Path.Combine(gameDir, "resources", "Saves");
                if (!Directory.Exists(dir)) dir = gameDir;
                Process.Start(new ProcessStartInfo(dir) { UseShellExecute = true });
            }
            catch (Exception) { SetText("SavedNote", T("Не удалось открыть папку.", "Could not open folder.")); }
        }

        bool Save()
        {
            try { settings.Save(); return true; }
            catch (Exception)
            {
                string error = T("Не удалось записать settings.ini. Проверьте права на запись в папку игры.",
                                 "Could not write settings.ini. Check write access to the game folder.");
                if (drawer.IsVisible) SetText("SavedNote", error);
                else Notice(error);
                return false;
            }
        }

        void Apply()
        {
            if (!Save()) return;
            previousValues.Clear();
            ShowSettings(false);
            play.Focus();
        }

        void OnKey(object sender, KeyEventArgs e)
        {
            bool editing = drawer.Visibility == Visibility.Visible;
            if (e.Key == Key.Escape)
            {
                if (editing) ShowSettings(false);
                else Close();
            }
            else if (e.Key == Key.L && Keyboard.Modifiers == ModifierKeys.None)
            {
                if (!e.IsRepeat) SetLanguage(!Ru);
            }
            else if (editing && (e.Key == Key.Left || e.Key == Key.A || e.Key == Key.Right || e.Key == Key.D))
            {
                var row = rows.Find(r => r.Value.IsKeyboardFocused);
                if (row == null) return;
                row.Step(e.Key == Key.Left || e.Key == Key.A ? -1 : 1);
            }
            else if (e.Key == Key.Up || e.Key == Key.W || e.Key == Key.Down || e.Key == Key.S)
            {
                var current = Keyboard.FocusedElement as UIElement;
                bool forward = e.Key == Key.Down || e.Key == Key.S;
                if (current != null)
                    current.MoveFocus(new TraversalRequest(forward ? FocusNavigationDirection.Next : FocusNavigationDirection.Previous));
            }
            else if (!editing && (e.Key == Key.Enter || e.Key == Key.Space) && !(Keyboard.FocusedElement is Button))
                Launch();
            else return;  // Native buttons handle Tab, Shift+Tab, Enter and Space.
            e.Handled = true;
        }

        public void RestoreWindow()
        {
            if (launching || !IsVisible) return;
            if (WindowState == WindowState.Minimized) WindowState = WindowState.Normal;
            Activate();
        }

        void Launch()
        {
            if (launching) return;
            string exe = Path.Combine(gameDir, "lada.exe");
            if (!File.Exists(exe))
            {
                Notice(T("Положите Launcher.exe в папку с lada.exe.", "Place Launcher.exe next to lada.exe."));
                return;
            }
            if (!settings.CanStart())
            {
                Notice(T("Нет шрифтов меню для этого разрешения. Проверьте папку resources/gui/fonts.",
                         "Menu fonts unavailable at this resolution. Check resources/gui/fonts."));
                return;
            }
            if (!Save()) return;
            launching = true;
            play.IsEnabled = false;
            try
            {
                using (var game = Process.Start(new ProcessStartInfo(exe) { WorkingDirectory = gameDir, UseShellExecute = false }))
                {
                    if (game == null) throw new InvalidOperationException();
                }
            }
            catch (Exception)
            {
                launching = false;
                play.IsEnabled = true;
                Notice(T("Не удалось запустить lada.exe.", "Could not start lada.exe."));
                play.Focus();
                return;
            }
            Hide();
            Application.Current.Shutdown();
        }
    }

    static class Program
    {
        // Scope the signal to this Windows session and installation. A separate
        // developer build can still be opened alongside the installed game.
        static string InstanceName(string dir)
        {
            using (var hash = SHA256.Create())
                return @"Local\OpenLRC-" + BitConverter.ToString(hash.ComputeHash(Encoding.UTF8.GetBytes(dir.ToUpperInvariant())));
        }

        [STAThread]
        static int Main()
        {
            string dir = System.IO.Path.GetDirectoryName(Assembly.GetExecutingAssembly().Location);
            bool first;
            using (var restore = new EventWaitHandle(false, EventResetMode.AutoReset, InstanceName(dir), out first))
            {
                if (!first)
                {
                    restore.Set();
                    return 0;
                }
                var app = new Application { ShutdownMode = ShutdownMode.OnMainWindowClose };
                LauncherWindow window;
                try { window = new LauncherWindow(dir); }
                catch (Exception ex)
                {
                    MessageBox.Show(ex.GetBaseException().Message, "OpenLRC", MessageBoxButton.OK, MessageBoxImage.Error);
                    return 1;
                }
                var registration = ThreadPool.RegisterWaitForSingleObject(restore, (state, timedOut) =>
                    window.Dispatcher.BeginInvoke(new Action(window.RestoreWindow)), null, Timeout.Infinite, false);
                try { return app.Run(window); }
                finally { registration.Unregister(null); }
            }
        }
    }
}
