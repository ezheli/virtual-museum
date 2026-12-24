namespace VirtualMuseum;

public enum VisitStatus { Created, Active, Completed, Cancelled }

public abstract class BaseVisit
{
    private static int lastId;
    private readonly List<int> viewedExhibitIds = [];
    private DateTimeOffset startTime, endTime;
    protected Museum Museum { get; }
    public int Id { get; } = ++lastId;
    public int VisitorId { get; }
    public VisitStatus Status { get; private set; } = VisitStatus.Created;
    public bool IsActive => Status == VisitStatus.Active;

    protected BaseVisit(Museum museum, int visitorId) { Museum = museum; VisitorId = visitorId; }

    internal void Start()
    {
        if (Status != VisitStatus.Created) throw new MuseumException("Повторный запуск посещения запрещён.");
        startTime = DateTimeOffset.UtcNow;
        Status = VisitStatus.Active;
    }

    protected void RequireActive()
    {
        if (!IsActive) throw new MuseumException("Посещение не активно.");
    }

    protected abstract void CheckView(int exhibitId);
    protected abstract void CheckFinish();

    public IReadOnlyList<int> GetViewedExhibits() => viewedExhibitIds.AsReadOnly();

    public bool ViewExhibit(int exhibitId)
    {
        RequireActive();
        CheckView(exhibitId);
        var exhibit = Museum.FindExhibit(exhibitId) ?? throw new MuseumException("Экспонат не принадлежит музею.");
        exhibit.Present();
        viewedExhibitIds.Add(exhibitId);
        return true;
    }

    public bool Finish()
    {
        RequireActive(); CheckFinish();
        endTime = DateTimeOffset.UtcNow; Status = VisitStatus.Completed;
        return true;
    }

    public bool Cancel()
    {
        RequireActive();
        endTime = DateTimeOffset.UtcNow; Status = VisitStatus.Cancelled;
        return true;
    }

    public TimeSpan GetDuration() => Status == VisitStatus.Created ? TimeSpan.Zero :
        (IsActive ? DateTimeOffset.UtcNow : endTime) - startTime;
}
