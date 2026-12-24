namespace VirtualMuseum;

public sealed class ExhibitSelection<T> where T : BaseExhibit, IPreviewable
{
    private readonly List<T> exhibits = [];

    public void Add(T exhibit)
    {
        if (exhibit is null || FindBy(exhibit.Id, item => item.Id) is not null)
            throw new MuseumException("Экспонат отсутствует или уже в подборке.");
        exhibits.Add(exhibit);
    }

    public bool Remove(int id)
    {
        int index = exhibits.FindIndex(exhibit => exhibit.Id == id);
        if (index < 0) return false;
        exhibits.RemoveAt(index);
        return true;
    }

    public IReadOnlyList<T> GetFiltered(ViewingDuration maximum)
    {
        List<T> result = [];
        foreach (T exhibit in exhibits)
            if (exhibit.IsAvailable && exhibit.RecommendedDuration.Seconds <= maximum.Seconds)
                result.Add(exhibit);
        return result.AsReadOnly();
    }

    public T? FindBy<TKey>(TKey key, Func<T, TKey> selector)
    {
        foreach (T exhibit in exhibits)
            if (EqualityComparer<TKey>.Default.Equals(selector(exhibit), key)) return exhibit;
        return null;
    }
}
