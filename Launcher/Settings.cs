using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Text;
using System.Text.RegularExpressions;

namespace OpenLRC
{
    // One byte per character keeps legacy Russian text, comments and unknown
    // configuration entries intact even on a non-Russian Windows installation.
    sealed class Ini
    {
        static readonly Encoding Bytes = Encoding.GetEncoding(28591);
        readonly string file;
        readonly string newline;
        readonly List<string> lines;
        readonly string original;
        static readonly Regex Header = new Regex(@"^\s*\[\s*([^\]]+?)\s*\]");
        static readonly Regex Entry = new Regex(@"^(\s*([^\s=;#'/]+)\s*(?:=\s*|\s+))(""[^""]*""|'[^']*'|.*?)(\s+[;#].*|\s*)$");

        public Ini(string path)
        {
            file = path;
            byte[] data;
            try { data = File.ReadAllBytes(path); }
            catch (FileNotFoundException) { data = new byte[0]; }
            original = Bytes.GetString(data);
            if (original.IndexOf('\0') >= 0) throw new InvalidDataException();
            newline = original.Contains("\n") && !original.Contains("\r\n") ? "\n" : "\r\n";
            lines = new List<string>(Regex.Split(original, @"\r\n|\n|\r"));
            if (lines.Count > 0 && lines[lines.Count - 1] == "") lines.RemoveAt(lines.Count - 1);
        }

        // Match the last entry in a repeated section, as the game does.
        int Find(string section, string key, out int end, out Match found)
        {
            bool active = false;
            end = -1;
            found = null;
            int index = -1;
            for (int i = 0; i < lines.Count; ++i)
            {
                string line = lines[i];
                var header = Header.Match(line);
                if (header.Success)
                {
                    active = String.Equals(header.Groups[1].Value, section, StringComparison.OrdinalIgnoreCase);
                    if (active) end = i + 1;
                    continue;
                }
                if (!active) continue;
                if (line.Trim().Length != 0) end = i + 1;
                var entry = Entry.Match(line);
                if (entry.Success && String.Equals(entry.Groups[2].Value, key, StringComparison.OrdinalIgnoreCase))
                {
                    index = i;
                    found = entry;
                }
            }
            return index;
        }

        public string Read(string section, string key, string fallback)
        {
            int end;
            Match match;
            return Find(section, key, out end, out match) < 0
                ? fallback : match.Groups[3].Value.Trim().Trim('"', '\'');
        }

        public void Set(string section, string key, string value)
        {
            int end;
            Match match;
            int index = Find(section, key, out end, out match);
            string token = value.Contains(" ") ? "\"" + value + "\"" : value;
            if (index >= 0)
            {
                lines[index] = match.Groups[1].Value + token + match.Groups[4].Value;
                return;
            }
            if (end < 0)
            {
                if (lines.Count > 0 && lines[lines.Count - 1].Length > 0) lines.Add("");
                lines.Add("[" + section + "]");
                end = lines.Count;
            }
            lines.Insert(end, key + "=" + token);
        }

        public void Commit()
        {
            string body = String.Join(newline, lines) + newline;
            if (body == original) return;
            string temp = file + "." + Guid.NewGuid().ToString("N") + ".tmp";
            try
            {
                File.WriteAllBytes(temp, Bytes.GetBytes(body));
                if (File.Exists(file))
                {
                    if ((File.GetAttributes(file) & FileAttributes.ReadOnly) != 0)
                        throw new UnauthorizedAccessException();
                    File.Replace(temp, file, null);
                }
                else File.Move(temp, file);
            }
            finally { if (File.Exists(temp)) File.Delete(temp); }
        }
    }

    sealed class Option
    {
        public readonly string Section, Key, Ru, En;
        public readonly string[] Values, Russian, English;
        public readonly int Default;
        public int Current;
        public string Value { get { return Values[Current]; } }

        public Option(string section, string key, string ru, string en, string initial,
                      string values = "off|on", string russian = null, string english = null)
        {
            Section = section;
            Key = key;
            Ru = ru;
            En = en;
            Values = values.Split('|');
            Default = Current = Array.IndexOf(Values, initial);
            if (Default < 0) throw new ArgumentException(key);
            if (values == "off|on")
            {
                if (russian == null) russian = "Выкл|Вкл";
                if (english == null) english = "Off|On";
            }
            Russian = russian == null ? Values : russian.Split('|');
            English = english == null ? Values : english.Split('|');
            if (Russian.Length != Values.Length || English.Length != Values.Length) throw new ArgumentException(key);
        }

        public void Load(Ini ini)
        {
            string value = ini.Read(Section, Key, "").ToLowerInvariant();
            if (Values[0] == "off" && Values.Length == 2)
            {
                if (value == "yes" || value == "true" || value == "1") value = "on";
                if (value == "no" || value == "false" || value == "0") value = "off";
            }
            if (Key == "resolution") value = GameSettings.NormalizeSize(value);
            Current = Array.IndexOf(Values, value);
            if (Current < 0) Current = Default;
        }
    }

    sealed class GameSettings
    {
        readonly string file;
        public bool Russian = true;
        public readonly List<Option> Options = new List<Option>();

        public static string NormalizeSize(string value)
        {
            Match m = Regex.Match(value, @"^\s*(\d{3,4})\s*[xX×]\s*(\d{3,4})\s*$");
            if (!m.Success) return "";
            int w = Int32.Parse(m.Groups[1].Value, CultureInfo.InvariantCulture);
            int h = Int32.Parse(m.Groups[2].Value, CultureInfo.InvariantCulture);
            if (w < 320 || h < 200 || w > 4096 || h > 4096) return "";
            return w + " x " + h;
        }

        public readonly bool ResolutionAdjusted;

        // GameProcessGuiDrawing loads a binary font for each family at the
        // selected size, falling back only to a matching generic .bin file.
        static bool HasFonts(string directory, string mode)
        {
            string size = mode.Replace(" x ", ".");
            foreach (string family in new[] { "MainMenu", "Button", "SimplyText" })
                if (!File.Exists(Path.Combine(directory, family + "." + size + ".bin")) &&
                    !File.Exists(Path.Combine(directory, family + ".bin"))) return false;
            return true;
        }

        string Fonts { get { return Path.Combine(Path.GetDirectoryName(file), "resources", "gui", "fonts"); } }
        public string Resolution { get { return Options.Find(o => o.Key == "resolution").Value; } }

        public bool CanStart()
        {
            return File.Exists(Path.Combine(Fonts, "fonts.blk")) && HasFonts(Fonts, Resolution);
        }

        public GameSettings(string dir)
        {
            file = Path.Combine(dir, "settings.ini");
            var ini = new Ini(file);
            Russian = ini.Read("launcher", "language", "ru") != "en";
            var modes = new List<string> {
                "640 x 480", "800 x 600", "1024 x 768", "1280 x 720", "1280 x 960", "1280 x 1024",
                "1366 x 768", "1600 x 900", "1600 x 1200", "1920 x 1080", "1920 x 1200", "2560 x 1440",
                "3440 x 1440", "3840 x 2160"
            };
            string custom = NormalizeSize(ini.Read("video", "resolution", ""));
            if (custom != "" && !modes.Contains(custom)) modes.Add(custom);
            if (Directory.Exists(Fonts))
            {
                var installed = modes.FindAll(mode => HasFonts(Fonts, mode));
                if (installed.Count > 0) modes = installed;
            }
            string recommended = modes.Contains("1024 x 768") ? "1024 x 768" : modes[0];
            ResolutionAdjusted = custom != "" && !modes.Contains(custom);

            Options.Add(new Option("video", "windowed", "Режим экрана", "Display mode", "on",
                "off|on", "Полный экран|В окне", "Fullscreen|Windowed"));
            Options.Add(new Option("video", "resolution", "Разрешение", "Resolution", recommended, String.Join("|", modes)));
            Options.Add(new Option("video", "hdr", "Освещение HDR", "HDR lighting", "on"));
            Options.Add(new Option("graphics", "anisotropy", "Анизотропная фильтрация", "Anisotropic filtering", "-1",
                "-1|0|1|2|4|8|16", "Авто|Выкл|1×|2×|4×|8×|16×", "Auto|Off|1×|2×|4×|8×|16×"));
            Options.Add(new Option("graphics", "texquality", "Качество текстур", "Texture quality", "medium",
                "low|medium|high", "Низкое|Среднее|Высокое", "Low|Medium|High"));
            Options.Add(new Option("graphics", "cartexquality", "Текстуры машин", "Car textures", "normal",
                "low|normal", "Низкие|Обычные", "Low|Normal"));
            Options.Add(new Option("graphics", "cardetail", "Детализация машин", "Car detail", "1",
                "0|1", "Низкая|Высокая", "Low|High"));
            Options.Add(new Option("graphics", "limitfps", "Ограничение FPS", "Frame rate limit", "on"));

            Options.Add(new Option("sound", "sound_enable", "Звук", "Sound", "on"));
            Options.Add(new Option("sound", "use_openal", "Звуковая система", "Audio system", "off",
                "off|on", "DirectSound|OpenAL", "DirectSound|OpenAL"));
            Options.Add(new Option("sound", "rate", "Частота, Гц", "Sample rate, Hz", "44100", "11025|22050|44100|48000|96000"));
            Options.Add(new Option("sound", "bits", "Разрядность, бит", "Bit depth", "16", "8|16"));
            Options.Add(new Option("sound", "channels", "Число каналов", "Channels", "32", "8|12|16|20|24|32|40|48|56|64"));
            Options.Add(new Option("sound", "stereo", "Стерео", "Stereo", "on"));
            Options.Add(new Option("sound", "use_hardware", "Аппаратное ускорение", "Hardware acceleration", "off"));
            Options.Add(new Option("sound", "EAX", "Эффекты EAX", "EAX effects", "off"));
            foreach (Option option in Options) option.Load(ini);
        }

        public bool SoundEnabled { get { return Options.Find(o => o.Key == "sound_enable").Value == "on"; } }

        public void Save()
        {
            // Re-read before merging so other sections and the selected startup mode survive.
            var ini = new Ini(file);
            ini.Set("!start", "INITED", "on");
            if (String.IsNullOrWhiteSpace(ini.Read("general", "scene", ""))) ini.Set("general", "scene", "Moscow");
            if (String.IsNullOrWhiteSpace(ini.Read("general", "start_mode", ""))) ini.Set("general", "start_mode", "MainMenu");
            foreach (Option option in Options) ini.Set(option.Section, option.Key, option.Value);
            ini.Set("launcher", "language", Russian ? "ru" : "en");
            ini.Commit();
        }
    }
}
