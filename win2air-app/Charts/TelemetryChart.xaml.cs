using System.Globalization;
using System.Runtime.InteropServices.WindowsRuntime;
using LiveChartsCore;
using LiveChartsCore.Defaults;
using LiveChartsCore.Kernel;
using LiveChartsCore.SkiaSharpView;
using LiveChartsCore.SkiaSharpView.Painting;
using Microsoft.UI.Xaml.Controls;
using Microsoft.UI.Xaml.Input;
using SkiaSharp;
using Windows.Foundation;

namespace Win2Air.Charts;

public sealed partial class TelemetryChart : UserControl
{
    private readonly LineSeries<ObservablePoint> _series = new()
    {
        GeometrySize = 0,
        LineSmoothness = 0,
        Fill = null
    };
    private readonly Axis _timeAxis = new() { TextSize = 12 };
    private readonly Axis _valueAxis = new() { MinLimit = 0, TextSize = 12 };
    private ObservablePoint[] _points = [];
    private int _windowSeconds;
    private int _metric = -1;
    private bool? _dark;
    private bool _updatePending;
    private Point? _pointer;

    public TelemetryChart()
    {
        InitializeComponent();
        PlotHost.PointerEntered += OnPointerMoved;
        PlotHost.PointerMoved += OnPointerMoved;
        PlotHost.PointerExited += (_, _) => ClearPointer();
        PlotHost.PointerCanceled += (_, _) => ClearPointer();
        Unloaded += (_, _) => ClearPointer();
        Chart.AnimationsSpeed = TimeSpan.Zero;
        Chart.Series = new ISeries[] { _series };
        Chart.XAxes = new[] { _timeAxis };
        Chart.YAxes = new[] { _valueAxis };
        // Measuring can fire before LiveCharts rejects an unusable draw margin.
        Chart.UpdateStarted += _ => _updatePending = false;
        Chart.CoreChart.Canvas.Validated += _ =>
        {
            if (_updatePending) RequestMeasure();
        };
        Chart.SizeChanged += (_, _) =>
        {
            _updatePending = true;
            Chart.CoreChart.Canvas.Invalidate();
        };
        Loaded += (_, _) => RefreshChart();
    }

    // Native callers provide bounded, already aggregated samples. NaN marks a
    // missing interval so disconnections never appear as zero traffic.
    public void Update([ReadOnlyArray] double[] ageSeconds,
                       [ReadOnlyArray] double[] values, int windowSeconds,
                       int metric, string label, bool dark)
    {
        if (!DispatcherQueue.HasThreadAccess)
            throw new InvalidOperationException("Charts must update on the UI thread.");
        if (ageSeconds.Length != values.Length || ageSeconds.Length > 120 ||
            windowSeconds is not (60 or 600 or 3600) || metric is < 0 or > 4)
            throw new ArgumentException("Chart samples or metric are invalid.");

        for (var index = 0; index < values.Length; ++index)
        {
            if (!double.IsFinite(ageSeconds[index]) || ageSeconds[index] < -windowSeconds ||
                ageSeconds[index] > 0 || double.IsInfinity(values[index]) || values[index] < 0)
                throw new ArgumentException("Chart sample is outside the visible range.");
        }

        // Keep chart entities alive across samples. Replacing them on every tick
        // also replaces their drawing state, even for unchanged aligned buckets.
        bool changed = _points.Length != values.Length;
        if (changed)
        {
            _points = new ObservablePoint[values.Length];
            for (var index = 0; index < values.Length; ++index)
                _points[index] = new ObservablePoint();
            _series.Values = _points;
        }
        for (var index = 0; index < values.Length; ++index)
        {
            var point = _points[index];
            double? value = double.IsNaN(values[index]) ? null : values[index];
            if (point.X != ageSeconds[index])
            {
                point.X = ageSeconds[index];
                changed = true;
            }
            if (point.Y != value)
            {
                point.Y = value;
                changed = true;
            }
        }
        if (_series.Name != label)
        {
            _series.Name = label;
            changed = true;
        }

        if (_dark != dark)
        {
            changed = true;
            _dark = dark;
            var foreground = new SKColor(dark ? 0xffc5c5c5u : 0xff606060u);
            var grid = new SKColor(dark ? 0xff454545u : 0xffd9d9d9u);
            var line = new SKColor(dark ? 0xffe0e0e0u : 0xff545454u);
            _series.Stroke = new SolidColorPaint(line, 2);
            _timeAxis.LabelsPaint = new SolidColorPaint(foreground);
            _timeAxis.SeparatorsPaint = null;
            _valueAxis.LabelsPaint = new SolidColorPaint(foreground);
            _valueAxis.SeparatorsPaint = new SolidColorPaint(grid);
        }
        if (_windowSeconds != windowSeconds)
        {
            changed = true;
            _windowSeconds = windowSeconds;
            _timeAxis.MinLimit = -windowSeconds;
            _timeAxis.MaxLimit = 0;
            _timeAxis.MinStep = windowSeconds / 6.0;
            _timeAxis.Labeler = age => windowSeconds > 60 && Math.Abs(age) >= 60
                ? $"{Math.Abs(age) / 60:0.#} min" : $"{Math.Abs(age):0} s";
        }
        if (_metric != metric)
        {
            _metric = metric;
            _valueAxis.Labeler = value => FormatValue(metric, value);
            changed = true;
        }

        if (changed || _updatePending) RefreshChart();
        if (changed && _pointer is not null) UpdateSampleTip();
    }

    private void OnPointerMoved(object sender, PointerRoutedEventArgs args)
    {
        _pointer = args.GetCurrentPoint(PlotHost).Position;
        UpdateSampleTip();
    }

    private void ClearPointer()
    {
        _pointer = null;
        SampleTip.Opacity = 0;
    }

    private void UpdateSampleTip()
    {
        if (_pointer is not Point position) return;
        var margin = Chart.CoreChart.DrawMarginLocation;
        var size = Chart.CoreChart.DrawMarginSize;
        var x = position.X - margin.X;
        var y = position.Y - margin.Y;
        if (size.Width <= 0 || x < 0 || x > size.Width || y < 0 || y > size.Height)
        {
            SampleTip.Opacity = 0;
            return;
        }

        var age = (x / size.Width - 1) * _windowSeconds;
        ObservablePoint? nearest = null;
        var distance = double.PositiveInfinity;
        foreach (var point in _points)
        {
            var difference = Math.Abs(point.X.GetValueOrDefault() - age);
            if (difference >= distance) continue;
            nearest = point;
            distance = difference;
        }

        if (nearest?.Y is not double value)
        {
            SampleTip.Opacity = 0;
            return;
        }

        var time = _timeAxis.Labeler(nearest.X.GetValueOrDefault());
        var content = $"{time}  {_series.Name}  {FormatValue(_metric, value)}";
        if (SampleTipText.Text != content) SampleTipText.Text = content;
        SampleTip.Opacity = 1;
    }

    private static string FormatValue(int metric, double value) => metric switch
    {
        0 => value >= 1_000_000 ? $"{value / 1_000_000:0.#} MB" :
             value >= 1_000 ? $"{value / 1_000:0.#} kB" : $"{value:0} B",
        2 => $"{value:0.#} ms",
        3 => value >= 1_000_000 ? $"{value / 1_000_000:0.#} Mbps" : $"{value / 1_000:0.#} kbps",
        4 => $"{value:0.#} /s",
        _ => value.ToString("N0", CultureInfo.CurrentCulture)
    };

    private void RefreshChart()
    {
        // LiveCharts skips measuring until the canvas paints a new frame.
        // Request that frame again if the previous update was skipped.
        if (_updatePending) Chart.CoreChart.Canvas.Invalidate();
        _updatePending = true;
        RequestMeasure();
    }

    private void RequestMeasure()
    {
        Chart.CoreChart.Update(new ChartUpdateParams { IsAutomaticUpdate = false });
    }
}
