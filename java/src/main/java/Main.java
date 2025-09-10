import entities.Playlist;
import entities.Track;
import utils.Exceptions;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== DEMO: Obj array Track[] ===");

        // 1) Создаём массив объектов
        Track[] tracks = new Track[] {
            new Track("Summer Breeze",  "Artist A", 210),
            new Track("Ocean Waves",    "Artist A", 195),
            new Track("Night Drive",    "Artist B", 240),
            new Track("Sunset Road",    "Artist B", 180),
            new Track("Morning Coffee", "Artist C", 150)
        };

        // 2) Выводим массив (индекс, название, артист, длительность в секундах)
        for (int i = 0; i < tracks.length; i++) {
            Track t = tracks[i];
            System.out.printf("%2d) %s — %s (%s)%n",
                i + 1,
                t.getTitle(),
                t.getArtist(),
                Track.humanizeDuration(t.getDuration()) // ← здесь используем статический метод
            );
        }
        System.out.println("Total created tracks (static counter): " + Track.getTotalCreated()); // использование статического поля

        // Минимальная демонстрация возврата через вспомогательный класс
        Playlist pl = new Playlist("Demo", "Console");
        pl.addTrack(tracks[0]);
        pl.addTrack(tracks[1]);

        java.util.concurrent.atomic.AtomicReference<Track> foundRef = new java.util.concurrent.atomic.AtomicReference<>();
        boolean found = pl.tryFindTrackById(tracks[1].getTrackID(), foundRef);

        System.out.println("\nID search in playlist:");
        System.out.println("searching: " + tracks[1].getTrackID());
        System.out.println(found ? "found: " + foundRef.get().getTitle() : "not found");

        // === ДЕМО: обработка строк ===
        System.out.println("\n-- String processing demo --");

        // Нормализация запроса: trim + toLowerCase
        String rawQuery = "  breeze  ";
        String query = rawQuery.trim().toLowerCase();
        System.out.println("rawQuery='" + rawQuery + "', normalized='" + query + "'");

        // Фильтр треков по подстроке в названии (без учёта регистра)
        System.out.println("Matches in titles:");
        for (Track t : tracks) {
            if (t.getTitle().toLowerCase().contains(query)) {
                System.out.println(" - " + t.getTitle());
            }
        }

        // Схлопывание лишних пробелов в названиях и объединение в одну строку
        String titlesJoined = java.util.Arrays.stream(tracks)
                .map(Track::getTitle)
                .map(s -> s.trim().replaceAll("\\s+", " "))       // обработка строк: trim + regex
                .sorted(String.CASE_INSENSITIVE_ORDER)            // сортировка без учёта регистра
                .reduce((a, b) -> a + ", " + b)                   // join без дополнительных импортов
                .orElse("");
        System.out.println("Titles: " + titlesJoined);

        // Дополнительно: применим нормализацию к одному объекту через fluent-сеттеры (демонстрация this)
        tracks[0]
            .setTitle(tracks[0].getTitle().trim().replaceAll("\\s+", " "))
            .setArtist(tracks[0].getArtist().trim());
        System.out.println("Normalized first track: " + tracks[0].getTitle() + " — " + tracks[0].getArtist());

        // === DEMO: try/catch/throw ===
        System.out.println("\n-- Exceptions --");
        try {
            int badSeconds = -10;
            if (badSeconds <= 0) {
                // «инициализация исключения» — явно создаём и бросаем
                throw new Exceptions.InvalidDurationException(badSeconds);
            }
            System.out.println("OK: duration = " + badSeconds);
        } catch (Exceptions.InvalidDurationException ex) {
            System.out.println("Invalid duration caught: " + ex.getMessage());
        } finally {
            System.out.println("finally: duration validation finished");
        }

        // Поиск в плейлисте и выброс TrackNotFoundException при отсутствии результата
        Playlist demo = new Playlist("Demo", "Console");
        demo.addTrack(tracks[0]); // кладём хотя бы один трек

        String lookupId = "NON_EXISTENT_ID";
        try {
            java.util.concurrent.atomic.AtomicReference<Track> ref =
                    new java.util.concurrent.atomic.AtomicReference<>();
            boolean ok = demo.tryFindTrackById(lookupId, ref);
            if (!ok) {
                // ещё одна «инициализация исключения»
                throw new Exceptions.TrackNotFoundException(lookupId);
            }
            System.out.println("Found track: " + ref.get().getTitle());
        } catch (Exceptions.TrackNotFoundException ex) {
            System.out.println("Not found caught: " + ex.getMessage());
        }

        // Пример со стандартным исключением
        try {
            String durStr = "2m30s";               // намеренно «плохие» данные
            int parsed = Integer.parseInt(durStr); // вызовет NumberFormatException
            System.out.println("Parsed = " + parsed);
        } catch (NumberFormatException ex) {
            System.out.println("Parse error: " + ex.getMessage());
        }

        // Короткий пример с датой и объединённым catch (показываем несколько типов)
        try {
            String date = "2024-06-15";
            int year = Integer.parseInt(date.substring(0, 4)); // ок
            System.out.println("Year = " + year);

            String badDate = "20";                                // слишком короткая строка
            int y2 = Integer.parseInt(badDate.substring(0, 4));   // может дать IndexOutOfBounds и/или NumberFormat
            System.out.println("Year2 = " + y2);
        } catch (IndexOutOfBoundsException | NumberFormatException ex) {
            System.out.println("Date parse error: " + ex.getClass().getSimpleName() + ": " + ex.getMessage());
        }

    }
}
