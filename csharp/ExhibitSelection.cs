namespace VirtualMuseum;

public sealed class ExhibitSelection<T> where T : BaseExhibit, IPreviewable
{
    private readonly List<T> exhibits = [];
    private Func<T, bool> filter = _ => true;

    public void Add(T exhibit)
    {
        if (exhibit is null || FindBy(exhibit.Id, item => item.Id) is not null)
            throw new MuseumException("Экспонат отсутствует или уже в подборке.");
        exhibits.Add(exhibit);
    }

    public bool Remove(int id) => exhibits.RemoveAll(exhibit => exhibit.Id == id) != 0;

    public void SetFilter(Func<T, bool> filter) =>
        this.filter = filter ?? throw new MuseumException("Фильтр не задан.");

    public IReadOnlyList<T> GetFiltered(ViewingDuration maximum) =>
        exhibits.Where(exhibit => exhibit.IsAvailable &&
            exhibit.RecommendedDuration.Seconds <= maximum.Seconds && filter(exhibit)).ToList().AsReadOnly();

    public T? FindBy<TKey>(TKey key, Func<T, TKey> selector) =>
        exhibits.Find(exhibit => EqualityComparer<TKey>.Default.Equals(selector(exhibit), key));
}
