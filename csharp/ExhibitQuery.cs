namespace VirtualMuseum;

public abstract record ExhibitQuery
{
    private ExhibitQuery() {}
    public sealed record ById(int Id) : ExhibitQuery;
    public sealed record ByTitle(string Title) : ExhibitQuery;
}
