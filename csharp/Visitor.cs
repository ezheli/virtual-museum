namespace VirtualMuseum;

public sealed class Visitor
{
    private static int lastId;
    private readonly List<BaseVisit> visits = [];
    public int Id { get; } = ++lastId;
    public string Name { get; }

    internal Visitor(string name) { Name = name; }
    public BaseVisit? GetActiveVisit() => visits.Count > 0 && visits[^1].IsActive ? visits[^1] : null;
    public bool HasActiveVisit => GetActiveVisit() is not null;
    public IReadOnlyList<BaseVisit> GetVisitHistory() => visits.AsReadOnly();

    private void RequireNoActiveVisit()
    {
        if (HasActiveVisit) throw new MuseumException("У посетителя уже есть активное посещение.");
    }

    internal FreeVisit StartFreeVisit(Museum museum)
    {
        RequireNoActiveVisit();
        var visit = new FreeVisit(museum, Id);
        visits.Add(visit); visit.Start();
        return visit;
    }

    internal GuidedVisit StartGuidedVisit(Museum museum, int routeId)
    {
        RequireNoActiveVisit();
        var visit = new GuidedVisit(museum, Id, routeId);
        visits.Add(visit); visit.Start();
        return visit;
    }
}
