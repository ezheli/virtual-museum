namespace VirtualMuseum;

public sealed class AudioExhibit : BaseExhibit, IPreviewable
{
    private readonly int audioLength;
    private readonly string narrator;

    public AudioExhibit(string title, string description, string author, string period,
        ViewingDuration duration, ExhibitMaterial material, int audioLength, string narrator)
        : base(title, description, author, period,
            duration, material)
    {
        if (audioLength <= 0 || duration.Seconds < audioLength)
            throw new MuseumException("Недопустимая длительность аудиозаписи или осмотра.");
        this.audioLength = audioLength;
        this.narrator = narrator;
        if (Diagnostics.TraceLifetime) Console.WriteLine("AudioExhibit: конструктор с параметрами");
    }

    public AudioExhibit(AudioExhibit other) : base(other)
    {
        audioLength = other.audioLength;
        narrator = other.narrator;
        if (Diagnostics.TraceLifetime) Console.WriteLine("AudioExhibit: копирование");
    }

    public new string TypeLabel() => "AudioExhibit";
    public void Preview()
    {
        if (!IsAvailable) throw new MuseumException("Предпросмотр недоступен.");
        Console.WriteLine($"Предпросмотр аудио: {Title}");
    }

    public override string Describe() => $"{DescribeCommon()}; аудио; диктор {narrator}; {audioLength} сек.";
    protected override void PresentMaterial() => Console.WriteLine($"Аудиозапись: {Title} / {Caption}");
    public override BaseExhibit Clone() => new AudioExhibit(this);

    public bool PlayFragment(int start, int end)
    {
        if (!IsAvailable || start < 0 || end <= start || end > audioLength)
            throw new MuseumException("Недоступный экспонат или границы фрагмента вне записи.");
        Console.WriteLine($"Фрагмент: {start}-{end} сек.");
        return true;
    }
}
