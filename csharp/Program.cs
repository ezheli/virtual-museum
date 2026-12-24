using VirtualMuseum;
using Duration = VirtualMuseum.ViewingDuration;

Console.OutputEncoding = System.Text.Encoding.UTF8;

static void ShowResult(string action, bool result) =>
    Console.WriteLine($"{action}: {(result ? "успех" : "отказ")}");

var painting = new ImageExhibit("Лунная ночь", "Пейзаж", "А. Куинджи", "1880",
    new Duration(90), new ExhibitMaterial("moon.jpg", "Исходная подпись"), 1200, 900, 300);
var audio = new AudioExhibit("Голос музея", "Экскурсия", "Музей", "2026",
    new Duration(120), new ExhibitMaterial("voice.mp3", "Вступление"), 90, "Анна");
var museum = new Museum("Виртуальный музей", "Бесплатное посещение");
int hall = museum.AddHall("Пейзажи", "Изобразительное искусство");
int second = museum.AddHall("Аудиозал", "Записи");
ShowResult("Размещение до регистрации", museum.PlaceExhibit(painting.Id, hall));
ShowResult("Регистрация картины", museum.RegisterExhibit(painting));
ShowResult("Повторная регистрация", museum.RegisterExhibit(painting));
ShowResult("Чужой ID", museum.PlaceExhibit(99999, hall));
ShowResult("Архивирование до выставления", museum.ArchiveExhibit(painting.Id));
ShowResult("Выставление без зала", museum.DisplayExhibit(painting.Id));
ShowResult("Размещение картины", museum.PlaceExhibit(painting.Id, hall));
ShowResult("Повторное размещение", museum.PlaceExhibit(painting.Id, second));
ShowResult("Выставление картины", museum.DisplayExhibit(painting.Id));
painting.Present();
ShowResult("Увеличение 200%", painting.Zoom(200));
ShowResult("Увеличение 400%", painting.Zoom(400));
ShowResult("Регистрация аудио", museum.RegisterExhibit(audio));
ShowResult("Размещение аудио", museum.PlaceExhibit(audio.Id, hall));
ShowResult("Выставление аудио", museum.DisplayExhibit(audio.Id));
ShowResult("Перемещение аудио", museum.MoveExhibit(audio.Id, second));
audio.Present();
ShowResult("Фрагмент 10-30", audio.PlayFragment(10, 30));
ShowResult("Фрагмент 80-100", audio.PlayFragment(80, 100));
museum.ShowHall(hall);
museum.ShowHall(second);
ShowResult("Архивирование картины", museum.ArchiveExhibit(painting.Id));
ShowResult("Просмотр архивной", painting.View());
ShowResult("Размещение архивной", museum.PlaceExhibit(painting.Id, hall));
museum.ShowCatalog();
ShowResult("Картина в каталоге", museum.FindExhibit(painting.Id) is not null);

var shallow = painting.ShallowClone();
var deep = painting.Clone();
shallow.UpdateCaption("Общая подпись");
Console.WriteLine($"После поверхностной: оригинал = {painting.Caption}, копия = {shallow.Caption}");
deep.UpdateCaption("Независимая подпись");
Console.WriteLine($"После глубокой: оригинал = {painting.Caption}, копия = {deep.Caption}");
Console.WriteLine($"Клон: {deep.Describe()}; создан = {deep.Status == ExhibitStatus.Created}");
Console.WriteLine($"Equals: {painting.Equals(deep)}; хеши равны: {painting.GetHashCode() == deep.GetHashCode()}");
Console.WriteLine($"Разные ссылки: {!ReferenceEquals(painting, deep)}; разные ID: {painting.Id != deep.Id}");
Console.WriteLine($"Картина равна аудио: {painting.Equals(audio)}");
var defaultImage = new ImageExhibit();
var copied = new ImageExhibit(defaultImage);
Console.WriteLine(copied);

Console.WriteLine("Полиморфный массив");
BaseExhibit[] exhibits = [painting.Clone(), audio.Clone()];
foreach (var exhibit in exhibits) Console.WriteLine(exhibit.Describe());

string title = painting.Title;
int position = title.IndexOf("ночь", StringComparison.Ordinal);
Console.WriteLine($"Строка: {title + " — музей"}; найдено: {position >= 0}; подстрока: {title[position..]}; сравнение: {title == "Лунная ночь"}");
var reference = painting;
reference.UpdateCaption("Через вторую ссылку");
Console.WriteLine($"Ссылка: {painting.Caption}");
var firstDuration = new Duration(90);
var secondDuration = firstDuration;
secondDuration.Extend(30);
Console.WriteLine($"Структура: {firstDuration.Seconds} / {secondDuration.Seconds}");


string journalPath = Path.Combine(AppContext.BaseDirectory, "museum-journal.log");
using (var journal = new EventJournal(journalPath))
{
    journal.Write("Демонстрация посещения музея.");
}
Console.WriteLine("После using.");

var observation = CreateUnreachableExhibit();
Console.WriteLine($"До сборки GC: {observation.IsAlive}");
GC.Collect();
GC.WaitForPendingFinalizers();
GC.Collect();
Console.WriteLine($"После сборки GC: {observation.IsAlive}");
GC.KeepAlive(painting);
GC.KeepAlive(audio);

[System.Runtime.CompilerServices.MethodImpl(System.Runtime.CompilerServices.MethodImplOptions.NoInlining)]
static WeakReference CreateUnreachableExhibit()
{
    var exhibit = new ImageExhibit();
    return new WeakReference(exhibit);
}
