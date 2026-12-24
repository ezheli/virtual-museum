using VirtualMuseum;
using Duration = VirtualMuseum.ViewingDuration;

Console.InputEncoding = Console.OutputEncoding = new System.Text.UTF8Encoding(false);
if (args.FirstOrDefault() != "--labs")
{
    new MuseumConsole().Run(args.FirstOrDefault() == "--empty");
    return;
}
Diagnostics.TraceLifetime = true;

static void ShowResult(string action, bool result) =>
    Console.WriteLine($"{action}: {(result ? "успех" : "отказ")}");

static void Attempt(string action, Func<bool> operation)
{
    try { ShowResult(action, operation()); }
    catch (MuseumException error) { Console.WriteLine($"{action}: MuseumException: {error.Message}"); }
    finally { Console.WriteLine($"finally: операция «{action}» завершена"); }
}

static void ShowPreview(IPreviewable exhibit) => exhibit.Preview();

static int CountItems<T>(IReadOnlyCollection<T> collection) => collection.Count;

static void ShowCollectionDemo(Museum museum, int paintingId, int audioId)
{
    Console.WriteLine("\n=== ЛР 7: коллекции и алгоритмы ===");
    int[] counts = museum.GetStatusCounts();
    Console.WriteLine($"Статусы (создан/выставлен/архив): {string.Join('/', counts)}");
    var catalog = museum.GetCatalog();
    Console.WriteLine($"MinBy / MaxBy: {catalog.MinBy(item => (item.RecommendedDuration.Seconds, item.Id))!.Title} / {catalog.MaxBy(item => (item.RecommendedDuration.Seconds, item.Id))!.Title}");
    Console.WriteLine($"record ID: {museum.Search(new ExhibitQuery.ById(paintingId))!.Title}; название: {museum.Search(new ExhibitQuery.ByTitle("Голос музея"))!.Id}");
    ShowResult("record: отсутствующий ID", museum.Search(new ExhibitQuery.ById(-1)) is null);
    Console.WriteLine($"ToList: {catalog.Count}");
    var available = catalog.Where(item => item.IsAvailable).ToList();
    Console.WriteLine($"Where.ToList: {available.Count}");
    available.Sort((a, b) => a.CompareTo(b));
    Console.WriteLine($"Sort: {string.Join(", ", available.Select(item => item.Title))}");
    {
        ReadOnlySpan<BaseExhibit> page = System.Runtime.InteropServices.CollectionsMarshal.AsSpan(available);
        Console.WriteLine($"ReadOnlySpan (первая строка): {page[..1][0].Title}");
    }
    var ids = available.Select(item => item.Id).ToList();
    Console.WriteLine($"Select: ID {string.Join(' ', ids)}");
    var titles = catalog.Where(item => item.IsAvailable).Select(item => item.Title);
    Console.WriteLine($"Ленивые Where + Select: {string.Join(", ", titles)}");
    ShowResult("Contains: картина в списке ID", ids.Contains(paintingId));
    Console.WriteLine($"Find: {museum.FindExhibit(audioId)!.Title}");
    ids.Remove(paintingId);
    Console.WriteLine($"Remove по значению: {ids.Count}");
    available.RemoveAll(item => item.Id == audioId);
    Console.WriteLine($"RemoveAll по условию: {available.Count}");
    ShowResult("Any: есть выставленные", catalog.Any(item => item.IsAvailable));
    int limit = 100;
    int snapshot = limit;
    Func<BaseExhibit, bool> byCopy = item => item.RecommendedDuration.Seconds <= snapshot;
    Func<BaseExhibit, bool> byVariable = item => item.RecommendedDuration.Seconds <= limit;
    limit = 150;
    var audio = museum.FindExhibit(audioId)!;
    Console.WriteLine($"Копия и захваченная переменная после изменения 100 -> 150: {byCopy(audio)} / {byVariable(audio)}");
    Console.WriteLine($"Обобщённый метод array/list: {CountItems(counts)}/{CountItems(catalog)}");
}

var painting = new ImageExhibit("Лунная ночь", "Пейзаж", "А. Куинджи", "1880",
    new Duration(90), new ExhibitMaterial("moon.jpg", "Исходная подпись"), 1200, 900, 300);
var audio = new AudioExhibit("Голос музея", "Экскурсия", "Музей", "2026",
    new Duration(120), new ExhibitMaterial("voice.mp3", "Вступление"), 90, "Анна");
var museum = new Museum("Виртуальный музей", "Бесплатное посещение");
int hall = museum.AddHall("Пейзажи", "Изобразительное искусство");
int second = museum.AddHall("Аудиозал", "Записи");
Attempt("Размещение до регистрации", () => museum.PlaceExhibit(painting.Id, hall));
Attempt("Регистрация картины", () => museum.RegisterExhibit(painting));
Attempt("Повторная регистрация", () => museum.RegisterExhibit(painting));
Attempt("Чужой ID", () => museum.PlaceExhibit(99999, hall));
Attempt("Архивирование до выставления", () => museum.ArchiveExhibit(painting.Id));
Attempt("Выставление без зала", () => museum.DisplayExhibit(painting.Id));
Attempt("Размещение картины", () => museum.PlaceExhibit(painting.Id, hall));
Attempt("Повторное размещение", () => museum.PlaceExhibit(painting.Id, second));
Attempt("Выставление картины", () => museum.DisplayExhibit(painting.Id));
painting.Present();
Attempt("Увеличение 200%", () => painting.Zoom(200));
Attempt("Увеличение 400%", () => painting.Zoom(400));
Attempt("Регистрация аудио", () => museum.RegisterExhibit(audio));
Attempt("Размещение аудио", () => museum.PlaceExhibit(audio.Id, hall));
Attempt("Выставление аудио", () => museum.DisplayExhibit(audio.Id));
Attempt("Перемещение аудио", () => museum.MoveExhibit(audio.Id, second));
audio.Present();
Attempt("Фрагмент 10-30", () => audio.PlayFragment(10, 30));
Attempt("Фрагмент 80-100", () => audio.PlayFragment(80, 100));
Console.WriteLine("\n=== ЛР 6: статический полиморфизм ===");
Console.WriteLine($"По ID: {museum.FindExhibit(painting.Id)?.Title}");
Console.WriteLine($"По названию: {museum.FindExhibit(audio.Title)?.Id}");
ShowResult("Отсутствующее название", museum.FindExhibit("Неизвестный экспонат") is null);
ViewingDuration imageTime = painting.RecommendedDuration, audioTime = audio.RecommendedDuration;
var total = imageTime + audioTime;
Console.WriteLine($"Сложение: {imageTime} + {audioTime} = {total}");
total += new ViewingDuration(30);
Console.WriteLine($"+= 30 с: {total}");
Console.WriteLine($"Сравнение: == {total == new ViewingDuration(240)}, != {imageTime != audioTime}, == разных {imageTime == audioTime}");
Attempt("Переполнение длительности", () =>
{
    var maximum = new ViewingDuration(int.MaxValue);
    maximum += new ViewingDuration(1);
    return true;
});
Console.WriteLine($"Вывод через BaseExhibit: {(BaseExhibit)painting}\n{(BaseExhibit)audio}");
Console.WriteLine($"Среднее int: {DurationStatistics.AverageDuration(90, 120)}; double: {DurationStatistics.AverageDuration(90.5, 120.5)}");
// DurationStatistics.AverageDuration("90", "120"); // Ошибка: INumber<T>.

var images = new ExhibitSelection<ImageExhibit>();
var recordings = new ExhibitSelection<AudioExhibit>();
images.Add(painting);
recordings.Add(audio);
Console.WriteLine($"Подборка изображений, поиск ID: {images.FindBy(painting.Id, item => item.Id)?.Title}");
Console.WriteLine($"Подборка аудио, поиск названия: {recordings.FindBy(audio.Title, item => item.Title)?.Title}");
Console.WriteLine($"До 100 с: изображения = {images.GetFiltered(new ViewingDuration(100)).Count}, аудио = {recordings.GetFiltered(new ViewingDuration(100)).Count}");
Console.WriteLine($"Фильтр Func до замены: {images.GetFiltered(new ViewingDuration(200)).Count}");
images.SetFilter(item => item.RecommendedDuration.Seconds < 60);
Console.WriteLine($"Фильтр Func после замены: {images.GetFiltered(new ViewingDuration(200)).Count}");
ShowCollectionDemo(museum, painting.Id, audio.Id);
Attempt("Повтор в подборке", () => { images.Add(painting); return true; });
ShowResult("Удаление из подборки", recordings.Remove(audio.Id));
ShowResult("Аудио осталось в музее", museum.FindExhibit(audio.Id) is not null);
Console.WriteLine("=== Продолжение сценариев ЛР 5 ===");
BaseExhibit baseExhibit = painting;
Console.WriteLine($"Раннее: {baseExhibit.TypeLabel()} / {painting.TypeLabel()}");
Console.WriteLine($"Позднее: {baseExhibit.Describe()}");
ShowPreview(painting); ShowPreview(audio);
Console.WriteLine($"is ImageExhibit: {baseExhibit is ImageExhibit}; is AudioExhibit: {baseExhibit is AudioExhibit}");
Console.WriteLine($"as ImageExhibit: {baseExhibit as ImageExhibit is not null}; as AudioExhibit: {baseExhibit as AudioExhibit is not null}");
List<BaseExhibit> comparable = [painting, audio];
comparable.Sort();
Console.WriteLine($"IComparable: {comparable[0].Title}, {comparable[1].Title}");

museum.MoveExhibit(audio.Id, hall);
int visitor = museum.RegisterVisitor("Мария");
var free = museum.StartFreeVisit(visitor);
Attempt("Чужой зал", () => free.EnterHall(99999));
free.EnterHall(hall);
Console.WriteLine($"ShortestFirst: {free.GetRecommendedExhibit()!.Title}");
free.SetRecommendationPolicy(new AlphabeticalOrder());
Console.WriteLine($"AlphabeticalOrder: {free.GetRecommendedExhibit()!.Title}");
Attempt("Второе активное посещение", () => { museum.StartFreeVisit(visitor); return true; });
free.ViewExhibit(audio.Id);
Console.WriteLine($"После просмотра: {free.GetRecommendedExhibit()!.Title}");
free.ViewExhibit(audio.Id);
free.Finish();
Attempt("Просмотр после завершения", () => free.ViewExhibit(audio.Id));

int route = museum.CreateRoute("Знакомство", "Два экспоната");
Attempt("Публикация пустого маршрута", () => museum.PublishRoute(route));
var unshown = new ImageExhibit();
museum.RegisterExhibit(unshown);
museum.AddRouteExhibit(route, unshown.Id);
Attempt("Публикация с невыставленным экспонатом", () => museum.PublishRoute(route));
museum.GetRoute(route).RemoveExhibit(unshown.Id);
museum.AddRouteExhibit(route, painting.Id);
museum.AddRouteExhibit(route, audio.Id);
Attempt("Повтор экспоната в маршруте", () => museum.AddRouteExhibit(route, audio.Id));
museum.GetRoute(route).MoveExhibit(audio.Id, 0);
museum.GetRoute(route).MoveExhibit(painting.Id, 0);
Console.WriteLine($"Длительность маршрута: {museum.GetRoute(route).GetEstimatedDuration()}");
museum.PublishRoute(route);
var guided = museum.StartGuidedVisit(visitor, route);
Attempt("Архивирование маршрута с экскурсией", () => museum.ArchiveRoute(route));
Attempt("Архивирование экспоната в маршруте", () => museum.ArchiveExhibit(painting.Id));
Attempt("Просмотр вне порядка", () => guided.ViewExhibit(audio.Id));
Attempt("Раннее завершение экскурсии", () => guided.Finish());
Console.WriteLine($"Прогресс после отказов: {guided.Progress}");
Console.WriteLine($"Текущий зал экскурсии: {guided.GetCurrentHall()}");
guided.ViewExhibit(painting.Id);
guided.ViewExhibit(audio.Id);
guided.Finish();
var cancelled = museum.StartGuidedVisit(visitor, route);
cancelled.Cancel();
Attempt("Просмотр после прерывания", () => cancelled.ViewExhibit(painting.Id));
museum.ArchiveRoute(route);
Console.WriteLine($"История посещений: {museum.GetVisitor(visitor).GetVisitHistory().Count}");
museum.MoveExhibit(audio.Id, second);
museum.ShowHall(hall);
museum.ShowHall(second);
Attempt("Архивирование картины", () => museum.ArchiveExhibit(painting.Id));
Attempt("Просмотр архивной", () => painting.View());
Attempt("Размещение архивной", () => museum.PlaceExhibit(painting.Id, hall));
Console.WriteLine($"Статусы после архива (создан/выставлен/архив): {string.Join('/', museum.GetStatusCounts())}");
museum.ShowCatalog();
ShowResult("Картина в каталоге", museum.FindExhibit(painting.Id) is not null);

var shallow = painting.ShallowClone();
var deep = painting.Clone();
shallow.UpdateCaption("Общая подпись");
Console.WriteLine($"После поверхностной: оригинал = {painting.Caption}, копия = {shallow.Caption}");
deep.UpdateCaption("Независимая подпись");
Console.WriteLine($"После глубокой: оригинал = {painting.Caption}, копия = {deep.Caption}");
Console.WriteLine($"Клон: {deep.Describe()}; создан = {deep.Status == ExhibitStatus.Created}");
Console.WriteLine($"Операторы экспонатов: == копии {painting == deep}, != аудио {painting != (BaseExhibit)audio}, == null {museum.FindExhibit(-1) == null}");
Console.WriteLine($"Equals: {painting.Equals(deep)}; хеши равны: {painting.GetHashCode() == deep.GetHashCode()}");
Console.WriteLine($"Разные ссылки: {!ReferenceEquals(painting, deep)}; разные ID: {painting.Id != deep.Id}");
Console.WriteLine($"Картина равна аудио: {painting.Equals(audio)}");
var defaultImage = new ImageExhibit();
var copied = new ImageExhibit(defaultImage);
Console.WriteLine(copied);

Console.WriteLine("Полиморфный List");
List<BaseExhibit> exhibits = [painting.Clone(), audio.Clone()];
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
