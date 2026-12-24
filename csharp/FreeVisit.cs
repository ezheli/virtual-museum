namespace VirtualMuseum;

public sealed class FreeVisit : BaseVisit
{
    private int? currentHallId;
    private IRecommendationPolicy recommendationPolicy = new ShortestFirst();

    internal FreeVisit(Museum museum, int visitorId) : base(museum, visitorId) {}

    public bool EnterHall(int hallId)
    {
        RequireActive();
        Museum.GetHall(hallId);
        currentHallId = hallId;
        return true;
    }

    public IReadOnlyList<BaseExhibit> GetAvailableExhibits()
    {
        RequireActive();
        return currentHallId is int id ? Museum.GetHall(id).GetDisplayedExhibits() : [];
    }

    protected override void CheckView(int exhibitId)
    {
        if (currentHallId is not int id || !Museum.GetHall(id).ContainsExhibit(exhibitId))
            throw new MuseumException("Экспонат вне текущего зала.");
    }

    protected override void CheckFinish() {}

    public BaseExhibit? GetRecommendedExhibit()
    {
        List<BaseExhibit> candidates = [];
        foreach (var exhibit in GetAvailableExhibits())
            if (!GetViewedExhibits().Contains(exhibit.Id)) candidates.Add(exhibit);
        return recommendationPolicy.Recommend(candidates);
    }

    public bool SetRecommendationPolicy(IRecommendationPolicy policy)
    {
        RequireActive();
        recommendationPolicy = policy ?? throw new MuseumException("Стратегия не задана.");
        return true;
    }
}
