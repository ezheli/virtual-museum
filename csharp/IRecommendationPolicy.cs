namespace VirtualMuseum;

public interface IRecommendationPolicy
{
    BaseExhibit? Recommend(IReadOnlyList<BaseExhibit> exhibits);
}

public sealed class ShortestFirst : IRecommendationPolicy
{
    public BaseExhibit? Recommend(IReadOnlyList<BaseExhibit> exhibits)
    {
        BaseExhibit? best = null;
        foreach (var exhibit in exhibits)
            if (best is null || exhibit.RecommendedDuration.Seconds < best.RecommendedDuration.Seconds ||
                (exhibit.RecommendedDuration.Seconds == best.RecommendedDuration.Seconds && exhibit.Id < best.Id))
                best = exhibit;
        return best;
    }
}

public sealed class AlphabeticalOrder : IRecommendationPolicy
{
    public BaseExhibit? Recommend(IReadOnlyList<BaseExhibit> exhibits)
    {
        BaseExhibit? best = null;
        foreach (var exhibit in exhibits)
            if (best is null || exhibit.CompareTo(best) < 0) best = exhibit;
        return best;
    }
}
