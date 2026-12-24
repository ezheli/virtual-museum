namespace VirtualMuseum;

public enum RouteStatus { Draft, Published, Archived }

public sealed class TourRoute
{
    private static int lastId;
    private readonly LinkedList<BaseExhibit> exhibits = new();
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

    public bool ContainsExhibit(int id) => exhibits.Any(exhibit => exhibit.Id == id);

    internal void AddExhibit(BaseExhibit? exhibit)
    {
        RequireDraft();
        if (exhibit is null || ContainsExhibit(exhibit.Id)) throw new MuseumException("Экспонат отсутствует или уже в маршруте.");
        _ = new ViewingDuration(GetEstimatedDuration()) + exhibit.RecommendedDuration;
        exhibits.AddLast(exhibit);
    }

    private LinkedListNode<BaseExhibit>? FindNode(int id)
    {
        for (var node = exhibits.First; node is not null; node = node.Next)
            if (node.Value.Id == id) return node;
        return null;
    }

    public void RemoveExhibit(int id)
    {
        RequireDraft();
        var node = FindNode(id) ?? throw new MuseumException("Экспонат отсутствует в маршруте.");
        exhibits.Remove(node);
    }

    public void MoveExhibit(int id, int position)
    {
        RequireDraft();
        var node = FindNode(id);
        if (node is null || position < 0 || position >= exhibits.Count)
            throw new MuseumException("Неверная позиция или экспонат.");
        exhibits.Remove(node);
        if (position == exhibits.Count)
            exhibits.AddLast(node);
        else
        {
            var target = exhibits.First!;
            for (int i = 0; i < position; i++) target = target.Next!;
            exhibits.AddBefore(target, node);
        }
    }

    public BaseExhibit GetExhibitAt(int position)
    {
        if (position < 0 || position >= exhibits.Count) throw new MuseumException("Позиция вне маршрута.");
        return exhibits.ElementAt(position);
    }

    public int GetEstimatedDuration() =>
        exhibits.Aggregate(new ViewingDuration(), (total, exhibit) => total + exhibit.RecommendedDuration).Seconds;

    internal void Publish()
    {
        RequireDraft();
        if (exhibits.Count == 0) throw new MuseumException("Пустой маршрут.");
        if (exhibits.Any(exhibit => !exhibit.IsAvailable))
            throw new MuseumException("Маршрут содержит невыставленный экспонат.");
        Status = RouteStatus.Published;
    }

    internal void Archive()
    {
        if (Status != RouteStatus.Published) throw new MuseumException("Архивировать можно опубликованный маршрут.");
        Status = RouteStatus.Archived;
    }
}
