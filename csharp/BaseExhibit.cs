namespace VirtualMuseum;

public abstract class BaseExhibit : IComparable<BaseExhibit>, IComparable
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
        this.material = material ?? throw new MuseumException("Материал не задан.");
        if (Diagnostics.TraceLifetime) Console.WriteLine($"BaseExhibit: конструктор с параметрами #{Id}");
    }

    protected BaseExhibit(BaseExhibit other)
        : this(other.Title, other.Description, other.Author, other.CreationPeriod,
               other.RecommendedDuration, other.material.Clone())
    {
        if (Diagnostics.TraceLifetime) Console.WriteLine($"BaseExhibit: копирование #{other.Id} -> #{Id}");
    }

    public static int GenerateId() => ++lastId;

    internal bool Register(int museumId)
    {
        if (this.museumId != 0 || Status != ExhibitStatus.Created)
            throw new MuseumException("Регистрация невозможна: экспонат уже принадлежит музею или не создан.");
        this.museumId = museumId;
        return true;
    }

    internal bool Display(int museumId)
    {
        if (this.museumId != museumId || Status != ExhibitStatus.Created)
            throw new MuseumException("Экспонат уже выставлен, архивирован или чужой.");
        Status = ExhibitStatus.Displayed;
        return true;
    }

    internal bool Archive(int museumId)
    {
        if (this.museumId != museumId || Status != ExhibitStatus.Displayed)
            throw new MuseumException("Архивировать можно только выставленный экспонат музея.");
        Status = ExhibitStatus.Archived;
        return true;
    }

    public void UpdateCaption(string caption) => material.UpdateCaption(caption);

    public bool Present()
    {
        if (!IsAvailable) throw new MuseumException("Экспонат недоступен для просмотра.");
        PresentMaterial();
        return true;
    }

    public bool View() => Present();

    protected abstract void PresentMaterial();
    protected string DescribeCommon() =>
        $"#{Id} {Title} / {Author} ({CreationPeriod}); {Description}; {RecommendedDuration.Seconds} сек.";
    public string TypeLabel() => "BaseExhibit";

    public int CompareTo(BaseExhibit? other)
    {
        if (other is null) return 1;
        int result = string.CompareOrdinal(Title, other.Title);
        return result != 0 ? result : Id.CompareTo(other.Id);
    }

    int IComparable.CompareTo(object? obj) => obj switch
    {
        null => 1,
        BaseExhibit other => CompareTo(other),
        _ => throw new ArgumentException("Ожидается экспонат.", nameof(obj))
    };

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

    public static bool operator ==(BaseExhibit? left, BaseExhibit? right) =>
        ReferenceEquals(left, right) || (left is not null && left.Equals(right));

    public static bool operator !=(BaseExhibit? left, BaseExhibit? right) => !(left == right);

    public override int GetHashCode() => HashCode.Combine(GetType(), Title, Author, CreationPeriod);
    public override string ToString() => Describe();
}
