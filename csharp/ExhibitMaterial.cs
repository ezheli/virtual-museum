namespace VirtualMuseum;

public sealed class ExhibitMaterial(string source, string caption)
{
    public string Source { get; } = source;
    public string Caption { get; private set; } = caption;
    public void UpdateCaption(string caption) => Caption = caption;
    public ExhibitMaterial Clone() => new(Source, Caption);
}

