// Native 2.5D background. All positions are in the same 1000 x 560 design
// space as Launcher.xaml. Only the scene is redrawn, never the window chrome.
using System;
using System.Diagnostics;
using System.Windows;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Threading;

namespace OpenLRC
{
    sealed class RainScene : FrameworkElement
    {
        const double Tau = Math.PI * 2;
        readonly Stopwatch elapsed = new Stopwatch();
        readonly DispatcherTimer timer = new DispatcherTimer(DispatcherPriority.Background);
        readonly BitmapImage street;
        readonly Pen[] rain = Pens(Color.FromRgb(194, 220, 247), .9);
        readonly Pen[] spray = Pens(Color.FromRgb(216, 226, 237), 1.4);
        readonly Pen[] reflection = Pens(Color.FromRgb(255, 199, 110), 1.5);
        readonly RadialGradientBrush lamps = Glow(Color.FromArgb(188, 255, 220, 158));
        readonly RadialGradientBrush sprayLight = Glow(Color.FromArgb(58, 206, 225, 251));
        readonly RadialGradientBrush red = Glow(Color.FromArgb(165, 255, 47, 21));
        readonly RadialGradientBrush reflectedSky = Glow(Color.FromArgb(97, 157, 214, 255));
        readonly RadialGradientBrush streetlight = Glow(Color.FromArgb(98, 255, 191, 105));
        readonly Geometry glass = Geometry.Parse(
            "M522,243 Q573,199 611,181 L753,170 689,229 Z M766,173 L808,176 846,234 730,239 Z M818,177 L878,194 909,235 858,234 Z");
        readonly Geometry body = Geometry.Parse(
            "M363,291 L532,249 698,235 669,260 565,286 Z M773,278 L921,251 951,279 925,286 812,312 803,369 761,393 762,329 740,302 Z");
        static readonly Point[] Headlights = { new Point(378, 313), new Point(556, 310) };
        readonly Particle[] drops = new Particle[360], mist = new Particle[285];
        double time;

        struct Particle
        {
            public double X, Y, Speed, Depth;
            public Particle(Random random)
            {
                X = random.NextDouble();
                Y = random.NextDouble();
                Speed = random.NextDouble();
                Depth = random.NextDouble();
            }
        }

        static RadialGradientBrush Glow(Color center)
        {
            var edge = Color.FromArgb(0, center.R, center.G, center.B);
            var brush = new RadialGradientBrush(center, edge);
            brush.Freeze();
            return brush;
        }

        // Per-draw opacity groups allocate intermediate surfaces on WPF's
        // software renderer. Put alpha directly on the brush instead.
        static Pen[] Pens(Color color, double thickness)
        {
            var pens = new Pen[33];
            for (int i = 0; i < pens.Length; i++)
            {
                pens[i] = new Pen(Theme.Brush(color, i / 32.0), thickness);
                pens[i].Freeze();
            }
            return pens;
        }

        public RainScene()
        {
            IsHitTestVisible = false;
            ClipToBounds = true;
            RenderOptions.SetBitmapScalingMode(this, BitmapScalingMode.Linear);
            street = new BitmapImage();
            street.BeginInit();
            street.CacheOption = BitmapCacheOption.OnLoad;
            street.UriSource = new Uri("pack://application:,,,/Artwork/Moscow.png");
            if (RenderCapability.Tier == 0) street.DecodePixelWidth = 1000;
            street.EndInit();
            street.Freeze();
            glass.Freeze();
            body.Freeze();
            var random = new Random(2108);
            for (int i = 0; i < drops.Length; ++i) drops[i] = new Particle(random);
            for (int i = 0; i < mist.Length; ++i) mist[i] = new Particle(random);
            // A wall clock keeps the animation speed independent of frame drops.
            timer.Interval = TimeSpan.FromMilliseconds(RenderCapability.Tier == 0 ? 50 : 33);
            timer.Tick += (s, e) => { time = elapsed.Elapsed.TotalSeconds; InvalidateVisual(); };
            Unloaded += (s, e) => SetRunning(false);
        }

        public void SetRunning(bool running)
        {
            if (running == timer.IsEnabled) return;
            if (running) { elapsed.Start(); timer.Start(); }
            else { timer.Stop(); elapsed.Stop(); }
        }

        static double Clamp(double x) { return Math.Max(0, Math.Min(1, x)); }
        static double Fraction(double x) { return x - Math.Floor(x); }

        // A tracking camera sees rain carried backward. Closer drops streak faster.
        void Rain(DrawingContext dc)
        {
            foreach (var p in drops)
            {
                double z = .17 + p.Depth * p.Depth;
                double x = Fraction(p.X + time * z * (.45 + p.Speed * .26)) * 1040 - 35;
                double y = Fraction(p.Y + time * z * .68) * 584 - 22;
                double light = y > 285 && y < 376 && x < 565 ? 1.7 : 1;
                int level = (int)((2 + z * 3.5) * light);
                dc.DrawLine(rain[level], new Point(x, y), new Point(x + 16 * z, y + 9 * z));
            }
        }

        // Two moving contact patches. Each particle makes a short ballistic arc
        // before falling back to the road. Fade with age rather than looping a tile.
        void WheelSpray(DrawingContext dc)
        {
            for (int i = 0; i < mist.Length; ++i)
            {
                var p = mist[i];
                bool front = i % 3 != 0;
                double life = .36 + p.Depth * .39;
                double t = Fraction(time / life + p.X);
                double x = (front ? 728 : 946) + 32 * p.Y + t * (70 + 135 * p.Depth);
                double y = (front ? 450 : 405) + 10 * p.Y - 4 * (10 + p.Speed * 62) * t * (1 - t) - t * 9;
                if (x > 1000) continue;
                int level = (int)(Math.Sin(t * Math.PI) * (3 + 10 * p.Depth));
                dc.DrawLine(spray[level], new Point(x, y),
                    new Point(x + 2.2 + p.Y * 4, y + (t - .5) * 4));
            }
            for (int i = 0; i < 6; ++i)
            {
                double f = Fraction(time * 1.3 + i / 6.0);
                double size = Math.Sin(Math.PI * f);
                dc.DrawEllipse(sprayLight, null, new Point(760 + 182 * f, 443 - 38 * f), 65 * size, 22 * size);
            }
        }

        void Lighting(DrawingContext dc)
        {
            double pulse = .5 - .5 * Math.Cos(time * Tau / 3.8);
            double flash = Math.Pow(pulse, 6);
            foreach (Point light in Headlights)
            {
                dc.DrawEllipse(lamps, null, light, 40 + 19 * pulse, 28 + 9 * pulse);
                dc.DrawEllipse(lamps, null, light, 65 + 118 * flash, 1.5 + flash * 1.5);
                dc.DrawEllipse(lamps, null, new Point(light.X - 30, light.Y + 1), 93 + flash * 45, 4);
                dc.DrawEllipse(lamps, null, new Point(light.X - 130, 324), 146 + flash * 40, 4 + flash * 5);
            }
            // Distant tail lights travel along the embankment behind the car.
            for (int i = 0; i < 3; ++i)
            {
                double x = Fraction(time * (.13 + .04 * i) + .36 * i) * 520;
                double y = 273 - x * .088;
                double f = Clamp((500 - x) / 78) * Clamp(x / 55);
                dc.DrawEllipse(i == 1 ? lamps : red, null, new Point(x, y), 37 * f, 2.7 * f);
            }
            // A warm band from each passing streetlight skims the wet road.
            double pass = Fraction(time * .57);
            double cx = -200 + 1450 * pass;
            // Reflections move across the angled glass faster than the painted panels.
            dc.PushClip(glass);
            dc.DrawEllipse(reflectedSky, null, new Point(cx * 1.16 - 98, 200), 74, 113);
            dc.DrawEllipse(streetlight, null, new Point(cx * 1.16 - 48, 180), 18, 68);
            dc.Pop();
            dc.PushClip(body);
            dc.DrawEllipse(streetlight, null, new Point(cx, 260), 108, 78);
            dc.DrawEllipse(reflectedSky, null, new Point(cx - 78, 301), 20, 132);
            dc.Pop();
            dc.DrawEllipse(lamps, null, new Point(cx, 510), 164, 6);
            dc.DrawEllipse(red, null, new Point(cx - 110, 547), 187, 7);
            for (int i = 0; i < 60; ++i)
            {
                double f = Fraction(drops[i].Y + time * .76);
                double x = cx + drops[i].X * 220 - 110;
                double y = 490 + 60 * f - .10 * (x - cx);
                dc.DrawLine(reflection[(int)(10 * Math.Sin(Math.PI * f))],
                    new Point(x, y), new Point(x + 28, y - 4));
            }
        }

        protected override void OnRender(DrawingContext dc)
        {
            dc.DrawImage(street, new Rect(0, 0, 1000, 560));
            Lighting(dc);
            WheelSpray(dc);
            Rain(dc);
        }
    }
}
