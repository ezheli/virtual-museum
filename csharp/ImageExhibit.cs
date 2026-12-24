namespace VirtualMuseum;

public sealed class ImageExhibit : BaseExhibit, IPreviewable
{
    private readonly int width, height, maxZoom;

    public ImageExhibit() : this("Без названия", "", "Неизвестен", "Неизвестен",
        new ViewingDuration(60), new ExhibitMaterial("material", "Описание"), 100, 100, 200)
    {
        if (Diagnostics.TraceLifetime) Console.WriteLine("ImageExhibit: конструктор по умолчанию");
    }

    public ImageExhibit(string title, string description, string author, string period,
        ViewingDuration duration, ExhibitMaterial material, int width, int height, int maxZoom)
        : base(title, description, author, period, duration, material)
    {
        if (width <= 0 || height <= 0 || maxZoom < 100)
            throw new MuseumException("Недопустимые размеры или максимальный масштаб изображения.");
        this.width = width;
        this.height = height;
        this.maxZoom = maxZoom;
        if (Diagnostics.TraceLifetime) Console.WriteLine("ImageExhibit: конструктор с параметрами");
    }

    public ImageExhibit(ImageExhibit other) : base(other)
    {
        width = other.width;
        height = other.height;
        maxZoom = other.maxZoom;
        if (Diagnostics.TraceLifetime) Console.WriteLine("ImageExhibit: копирование");
    }

    public new string TypeLabel() => "ImageExhibit";
    public void Preview()
    {
        if (!IsAvailable) throw new MuseumException("Предпросмотр недоступен.");
        Console.WriteLine($"Предпросмотр изображения: {Title}");
    }

    public override string Describe() => base.Describe() + $"; изображение {width}x{height}, до {maxZoom}%";
    protected override void PresentMaterial() => Console.WriteLine($"Изображение: {Title} / {Caption}");
    public override BaseExhibit Clone() => new ImageExhibit(this);

    public bool Zoom(int percent)
    {
        if (!IsAvailable || percent < 100 || percent > maxZoom)
            throw new MuseumException("Недоступный экспонат или недопустимый масштаб.");
        Console.WriteLine($"Увеличение: {percent}%");
        return true;
    }
}
