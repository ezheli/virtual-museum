namespace VirtualMuseum;

public sealed class ImageExhibit : BaseExhibit
{
    private readonly int width, height, maxZoom;

    public ImageExhibit() : this("Без названия", "", "Неизвестен", "Неизвестен",
        new ViewingDuration(60), new ExhibitMaterial("material", "Описание"), 100, 100, 200)
    {
        Console.WriteLine("ImageExhibit: конструктор по умолчанию");
    }

    public ImageExhibit(string title, string description, string author, string period,
        ViewingDuration duration, ExhibitMaterial material, int width, int height, int maxZoom)
        : base(title, description, author, period, duration, material)
    {
        this.width = Math.Max(1, width);
        this.height = Math.Max(1, height);
        this.maxZoom = Math.Max(100, maxZoom);
        Console.WriteLine("ImageExhibit: конструктор с параметрами");
    }

    public ImageExhibit(ImageExhibit other) : base(other)
    {
        width = other.width;
        height = other.height;
        maxZoom = other.maxZoom;
        Console.WriteLine("ImageExhibit: копирование");
    }

    public override string Describe() => base.Describe() + $"; изображение {width}x{height}";
    protected override void PresentMaterial() => Console.WriteLine($"Изображение: {Title} / {Caption}");
    public override BaseExhibit Clone() => new ImageExhibit(this);

    public bool Zoom(int percent)
    {
        if (!IsAvailable || percent < 100 || percent > maxZoom) return false;
        Console.WriteLine($"Увеличение: {percent}%");
        return true;
    }
}

