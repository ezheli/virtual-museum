namespace VirtualMuseum;

public interface IRecommendationPolicy
{
    BaseExhibit? Recommend(IReadOnlyList<BaseExhibit> exhibits);
}

public sealed class ShortestFirst : IRecommendationPolicy
{
    public BaseExhibit? Recommend(IReadOnlyList<BaseExhibit> exhibits) =>
        exhibits.MinBy(exhibit => (exhibit.RecommendedDuration.Seconds, exhibit.Id));
}

public sealed class AlphabeticalOrder : IRecommendationPolicy
{
    public BaseExhibit? Recommend(IReadOnlyList<BaseExhibit> exhibits) =>
        exhibits.MinBy(exhibit => exhibit);
}
