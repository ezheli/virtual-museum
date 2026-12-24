# Виртуальный музей

Курсовой проект по программированию за третий семестр.

**Татаринов Никита Николаевич, группа ПИ-51**

В консольном приложении музей управляет залами и экспонатами. Демонстрация показывает работу классов и проверку правил музея. Команды выполняются из корня проекта в PowerShell.

## C++20

ЛР 7. Коллекции, алгоритмы и лямбда-функции.

Для сборки нужны Visual Studio Community 2022 и инструменты MSVC x64. Точка входа — `cpp/main.cpp`.

```powershell
cmd /d /c cpp\build.cmd
.\build\museum.exe
```

## C# / .NET 10

ЛР 7. Коллекции, алгоритмы и лямбда-функции.

Для сборки нужен .NET SDK 10. Точка входа — `csharp/Program.cs`.

```powershell
dotnet build .\csharp\VirtualMuseum.csproj
dotnet run --no-build --project .\csharp\VirtualMuseum.csproj
```
