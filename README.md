# orchestra-lab5

Лабораторна робота 5 з ООП: патерни проєктування на прикладі системи «Оркестр».

Автор: Никонюк Олександр, група КА-55.

Програма побудована на основі системи «Оркестр» з лабораторної роботи 3 (варіант 20).

## Застосовані патерни

- Фабричний метод (породжувальний): MusicianFactory і фабрики PermanentMusicianFactory, InvitedMusicianFactory, ConcertmasterFactory створюють музикантів замість ланцюжка умов у FileManager.
- Стратегія (поведінковий): FeeStrategy і стратегії RegularFeeStrategy, HolidayFeeStrategy, CharityFeeStrategy рахують гонорар виступу для звичайного, святкового (надбавка 50%) і благодійного (запрошеним 50%) концерту.

## Структура

```text
orchestra-lab5/
├── src/            <-- код C++ і файл музикантів orchestra.txt
├── docs/uml/       <-- діаграми класів (draw.io): лаба 3 і лаба 5
└── CMakeLists.txt  <-- збірка, ціль orchestra_lab5
```

## Запуск

Робоча папка запуску має бути src, бо програма читає файл orchestra.txt з поточної папки.
