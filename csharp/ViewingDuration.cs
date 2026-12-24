namespace VirtualMuseum;

public struct ViewingDuration
{
    public int Seconds { get; private set; }

    public ViewingDuration(int seconds)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(seconds);
        Seconds = seconds;
    }

    public void Extend(int seconds)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(seconds);
        Seconds = checked(Seconds + seconds);
    }

    public override readonly string ToString() => $"{Seconds / 60}:{Seconds % 60:D2}";
}

