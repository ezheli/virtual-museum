namespace VirtualMuseum;

public struct ViewingDuration
{
    public int Seconds { get; private set; }

    public ViewingDuration(int seconds)
    {
        if (seconds < 0) throw new MuseumException("Длительность не может быть отрицательной.");
        Seconds = seconds;
    }

    public void Extend(int seconds)
    {
        if (seconds < 0) throw new MuseumException("Длительность не может быть отрицательной.");
        Seconds = checked(Seconds + seconds);
    }

    public override readonly string ToString() => $"{Seconds / 60}:{Seconds % 60:D2}";
}

