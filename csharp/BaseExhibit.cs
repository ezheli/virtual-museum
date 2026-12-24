namespace VirtualMuseum;

public abstract class BaseExhibit
{
    private static int lastId;
    private ExhibitMaterial material;
    private int museumId;
    public int Id { get; private set; }
    public string Title { get; }
    public string Description { get; }
    public string Author { get; }
    public string CreationPeriod { get; }
    public ViewingDuration RecommendedDuration { get; }
    public ExhibitStatus Status { get; private set; } = ExhibitStatus.Created;
    public string Caption => material.Caption;
    public bool IsAvailable => Status == ExhibitStatus.Displayed;

    protected BaseExhibit(string title, string description, string author, string period,
        ViewingDuration duration, ExhibitMaterial material)
    {
        Id = GenerateId();
        Title = title;
        Description = description;
        Author = author;
        CreationPeriod = period;
        RecommendedDuration = duration;
        this.material = material;
        Console.WriteLine($"BaseExhibit: конструктор с параметрами #{Id}");
    }

    protected BaseExhibit(BaseExhibit other)
        : this(other.Title, other.Description, other.Author, other.CreationPeriod,
               other.RecommendedDuration, other.material.Clone())
    {
        Console.WriteLine($"BaseExhibit: копирование #{other.Id} -> #{Id}");
    }

    public static int GenerateId() => ++lastId;

    internal bool Register(int museumId)
    {
        if (this.museumId != 0 || Status != ExhibitStatus.Created) return false;
        this.museumId = museumId;
        return true;
    }

    internal bool Display(int museumId)
    {
        if (this.museumId != museumId || Status != ExhibitStatus.Created) return false;
        Status = ExhibitStatus.Displayed;
        return true;
    }

    internal bool Archive(int museumId)
    {
        if (this.museumId != museumId || Status != ExhibitStatus.Displayed) return false;
        Status = ExhibitStatus.Archived;
        return true;
    }

    public void UpdateCaption(string caption) => material.UpdateCaption(caption);

    public bool Present()
    {
        if (!IsAvailable) return false;
        PresentMaterial();
        return true;
    }

    public bool View() => Present();

    protected abstract void PresentMaterial();
    protected string DescribeCommon() =>
        $"#{Id} {Title} / {Author} ({CreationPeriod}); {Description}; {RecommendedDuration.Seconds} сек.";
    public virtual string Describe() => DescribeCommon();
    public abstract BaseExhibit Clone();

    public BaseExhibit ShallowClone()
    {
        var copy = (BaseExhibit)MemberwiseClone();
        copy.Id = GenerateId();
        copy.museumId = 0;
        copy.Status = ExhibitStatus.Created;
        return copy;
    }

    public override bool Equals(object? obj) =>
        obj is BaseExhibit other && GetType() == other.GetType() &&
        Title == other.Title && Author == other.Author && CreationPeriod == other.CreationPeriod;

    public override int GetHashCode() => HashCode.Combine(GetType(), Title, Author, CreationPeriod);
    public override string ToString() => Describe();
}

