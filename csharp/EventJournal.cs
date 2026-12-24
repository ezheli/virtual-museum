namespace VirtualMuseum;

internal sealed class EventJournal : IDisposable
{
    private StreamWriter? writer;

    public EventJournal(string path)
    {
        writer = new StreamWriter(path);
        Console.WriteLine("Журнал: файл открыт.");
    }

    public void Write(string message)
    {
        ObjectDisposedException.ThrowIf(writer is null, this);
        writer.WriteLine(message);
        Console.WriteLine($"Журнал: {message}");
    }

    public void Dispose()
    {
        if (writer is null)
            return;

        writer.Dispose();
        writer = null;
        Console.WriteLine("Журнал: файл закрыт (Dispose).");
    }
}

