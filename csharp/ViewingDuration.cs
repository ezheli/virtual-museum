namespace VirtualMuseum;

public struct ViewingDuration : IEquatable<ViewingDuration>
{
    public int Seconds { get; private set; }

    public ViewingDuration(int seconds)
    {
        if (seconds < 0) throw new MuseumException("Длительность не может быть отрицательной.");
        Seconds = seconds;
    }

    public void Extend(int seconds)
    {
        this += new ViewingDuration(seconds);
    }

    public static ViewingDuration operator +(ViewingDuration left, ViewingDuration right)
    {
        if (right.Seconds > int.MaxValue - left.Seconds)
            throw new MuseumException("Суммарная длительность слишком велика.");
        return new ViewingDuration(left.Seconds + right.Seconds);
    }

    public readonly bool Equals(ViewingDuration other) => Seconds == other.Seconds;
    public override readonly bool Equals(object? obj) => obj is ViewingDuration other && Equals(other);
    public override readonly int GetHashCode() => Seconds.GetHashCode();
    public static bool operator ==(ViewingDuration left, ViewingDuration right) => left.Equals(right);
    public static bool operator !=(ViewingDuration left, ViewingDuration right) => !left.Equals(right);

    public override readonly string ToString() => $"{Seconds / 60}:{Seconds % 60:D2}";
}
