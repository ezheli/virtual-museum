using System.Numerics;

namespace VirtualMuseum;

public static class DurationStatistics
{
    public static double AverageDuration<T>(params T[] samples) where T : INumber<T>
    {
        if (samples.Length == 0) throw new MuseumException("Нет данных для среднего времени.");
        double sum = 0;
        foreach (T value in samples) sum += double.CreateChecked(value);
        return sum / samples.Length;
    }
}
