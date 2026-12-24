namespace VirtualMuseum;

public enum RouteStatus { Draft, Published, Archived }

public sealed class TourRoute
{
    private static int lastId;
    private readonly List<BaseExhibit> exhibits = [];
    public int Id { get; } = ++lastId;
    public string Name { get; }
    public string Description { get; }
    public RouteStatus Status { get; private set; } = RouteStatus.Draft;
    public int ExhibitCount => exhibits.Count;

    internal TourRoute(string name, string description) { Name = name; Description = description; }

    private void RequireDraft()
    {
        if (Status != RouteStatus.Draft) throw new MuseumException("Редактировать можно только черновик.");
    }

    public bool ContainsExhibit(int id) => exhibits.Exists(exhibit => exhibit.Id == id);

    internal void AddExhibit(BaseExhibit? exhibit)
    {
        RequireDraft();
        if (exhibit is null || ContainsExhibit(exhibit.Id)) throw new MuseumException("Экспонат отсутствует или уже в маршруте.");
        exhibits.Add(exhibit);
    }

    public void RemoveExhibit(int id)
    {
        RequireDraft();
        int index = exhibits.FindIndex(exhibit => exhibit.Id == id);
        if (index < 0) throw new MuseumException("Экспонат отсутствует в маршруте.");
        exhibits.RemoveAt(index);
    }

    public void MoveExhibit(int id, int position)
    {
        RequireDraft();
        int index = exhibits.FindIndex(exhibit => exhibit.Id == id);
        if (index < 0 || position < 0 || position >= exhibits.Count) throw new MuseumException("Неверная позиция или экспонат.");
        var exhibit = exhibits[index];
        exhibits.RemoveAt(index);
        exhibits.Insert(position, exhibit);
    }

    public BaseExhibit GetExhibitAt(int position)
    {
        if (position < 0 || position >= exhibits.Count) throw new MuseumException("Позиция вне маршрута.");
        return exhibits[position];
    }

    public int GetEstimatedDuration()
    {
        ViewingDuration total = new();
        foreach (var exhibit in exhibits) total += exhibit.RecommendedDuration;
        return total.Seconds;
    }

    internal void Publish()
    {
        RequireDraft();
        if (exhibits.Count == 0) throw new MuseumException("Пустой маршрут.");
        foreach (var exhibit in exhibits)
            if (!exhibit.IsAvailable) throw new MuseumException("Маршрут содержит невыставленный экспонат.");
        Status = RouteStatus.Published;
    }

    internal void Archive()
    {
        if (Status != RouteStatus.Published) throw new MuseumException("Архивировать можно опубликованный маршрут.");
        Status = RouteStatus.Archived;
    }
}
