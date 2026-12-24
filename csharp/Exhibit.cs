namespace VirtualMuseum;

public class Exhibit
{
    private static int nextId;

    public int Id { get; }
    public string Title { get; }
    public string Description { get; }
    public ExhibitStatus Status { get; private set; } = ExhibitStatus.Created;
    internal Museum? RegisteredMuseum { get; private set; }
    internal Hall? CurrentHall { get; private set; }
    public bool IsAvailable => Status == ExhibitStatus.Displayed && CurrentHall is not null;

    public Exhibit(string title, string description)
    {
        Id = Interlocked.Increment(ref nextId);
        Title = title;
        Description = description;
        Console.WriteLine($"Создан экспонат #{Id} «{Title}»");
    }

    ~Exhibit()
    {
        Console.WriteLine($"Финализирован экспонат #{Id} «{Title}» (GC).");
    }

    internal bool RegisterTo(Museum museum)
    {
        if (RegisteredMuseum is not null || Status == ExhibitStatus.Archived)
        {
            Console.WriteLine("Отказ: экспонат уже зарегистрирован или архивирован.");
            return false;
        }

        RegisteredMuseum = museum;
        return true;
    }

    internal bool PlaceIn(Hall hall)
    {
        if (CurrentHall is not null || Status == ExhibitStatus.Archived)
        {
            Console.WriteLine("Отказ: экспонат уже размещён или архивирован.");
            return false;
        }

        CurrentHall = hall;
        return true;
    }

    internal void DetachFrom(Hall hall)
    {
        if (ReferenceEquals(CurrentHall, hall))
            CurrentHall = null;
    }

    internal bool Display()
    {
        if (Status != ExhibitStatus.Created || CurrentHall is null)
        {
            Console.WriteLine("Отказ: выставить можно только созданный экспонат в зале.");
            return false;
        }

        Status = ExhibitStatus.Displayed;
        Console.WriteLine($"Выставлен экспонат «{Title}»");
        return true;
    }

    internal bool Archive()
    {
        if (Status != ExhibitStatus.Displayed)
        {
            Console.WriteLine("Отказ: архивировать можно только выставленный экспонат.");
            return false;
        }

        Status = ExhibitStatus.Archived;
        CurrentHall?.RemoveExhibit(this);
        Console.WriteLine($"Архивирован экспонат «{Title}»");
        return true;
    }

    public void Describe() => Console.WriteLine(this);

    public bool View()
    {
        if (!IsAvailable)
        {
            Console.WriteLine($"Отказ: «{Title}» недоступен для просмотра.");
            return false;
        }

        Console.WriteLine($"Просмотр «{Title}»: {Description}");
        return true;
    }

    public override string ToString()
    {
        string state = Status switch
        {
            ExhibitStatus.Created => "Создан",
            ExhibitStatus.Displayed => "Выставлен",
            ExhibitStatus.Archived => "Архивирован",
            _ => Status.ToString()
        };

        return $"#{Id} «{Title}» | {state} | Зал: {CurrentHall?.Name ?? "отсутствует"}";
    }
}
