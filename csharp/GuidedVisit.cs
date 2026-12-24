namespace VirtualMuseum;

public sealed class GuidedVisit : BaseVisit
{
    public int RouteId { get; }
    public int Progress => GetViewedExhibits().Count;

    internal GuidedVisit(Museum museum, int visitorId, int routeId) : base(museum, visitorId) { RouteId = routeId; }

    public BaseExhibit? GetCurrentExhibit()
    {
        RequireActive();
        var route = Museum.GetRoute(RouteId);
        return Progress == route.ExhibitCount ? null : route.GetExhibitAt(Progress);
    }

    public int? GetCurrentHall() => GetCurrentExhibit() is BaseExhibit exhibit ? Museum.GetExhibitHall(exhibit.Id) : null;

    protected override void CheckView(int exhibitId)
    {
        if (GetCurrentExhibit()?.Id != exhibitId) throw new MuseumException("Нарушен порядок экскурсии.");
    }

    protected override void CheckFinish()
    {
        if (Progress != Museum.GetRoute(RouteId).ExhibitCount) throw new MuseumException("Маршрут ещё не пройден.");
    }
}
