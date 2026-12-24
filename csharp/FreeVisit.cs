namespace VirtualMuseum;

public sealed class FreeVisit : BaseVisit
{
    private int? currentHallId;
    private IRecommendationPolicy recommendationPolicy = new ShortestFirst();

    internal FreeVisit(Museum museum, int visitorId) : base(museum, visitorId) {}

    public int? CurrentHall => currentHallId;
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

    public BaseExhibit GetAvailableExhibit(int id)
    {
        RequireActive();
        CheckView(id);
        return Museum.FindExhibit(id) is { IsAvailable: true } exhibit
            ? exhibit : throw new MuseumException("Экспонат недоступен для просмотра.");
    }

    protected override void CheckView(int exhibitId)
    {
        if (currentHallId is not int id || !Museum.GetHall(id).ContainsExhibit(exhibitId))
            throw new MuseumException("Экспонат вне текущего зала.");
    }

    protected override void CheckFinish() {}

    public BaseExhibit? GetRecommendedExhibit()
    {
        var viewed = GetViewedExhibits();
        var candidates = GetAvailableExhibits().Where(exhibit => !viewed.Contains(exhibit.Id)).ToList();
        return recommendationPolicy.Recommend(candidates);
    }

    public bool SetRecommendationPolicy(IRecommendationPolicy policy)
    {
        RequireActive();
        recommendationPolicy = policy ?? throw new MuseumException("Стратегия не задана.");
        return true;
    }
}
