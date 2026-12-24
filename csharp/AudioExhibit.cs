namespace VirtualMuseum;

public sealed class AudioExhibit : BaseExhibit
{
    private readonly int audioLength;
    private readonly string narrator;

    public AudioExhibit(string title, string description, string author, string period,
        ViewingDuration duration, ExhibitMaterial material, int audioLength, string narrator)
        : base(title, description, author, period,
            new ViewingDuration(Math.Max(duration.Seconds, Math.Max(1, audioLength))), material)
    {
        this.audioLength = Math.Max(1, audioLength);
        this.narrator = narrator;
        Console.WriteLine("AudioExhibit: конструктор с параметрами");
    }

    public AudioExhibit(AudioExhibit other) : base(other)
    {
        audioLength = other.audioLength;
        narrator = other.narrator;
        Console.WriteLine("AudioExhibit: копирование");
    }

    public override string Describe() => $"Аудио: {Title}; диктор {narrator}; {audioLength} сек.";
    protected override void PresentMaterial() => Console.WriteLine($"Аудиозапись: {Title} / {Caption}");
    public override BaseExhibit Clone() => new AudioExhibit(this);

    public bool PlayFragment(int start, int end)
    {
        if (!IsAvailable || start < 0 || end <= start || end > audioLength) return false;
        Console.WriteLine($"Фрагмент: {start}-{end} сек.");
        return true;
    }
}

