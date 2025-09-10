package users;

import entities.Release;
import java.util.ArrayList;
import java.util.List;

/**
 * Класс, представляющий музыканта на музыкальной платформе.
 * Наследуется от базового класса User и добавляет функциональность работы с музыкальными релизами.
 */
public class Musician extends User {
    private List<Release> releases = new ArrayList<>();

    /**
     * Конструктор музыканта.
     * 
     * @param name     Имя музыканта или название группы
     * @param login    Логин
     * @param password Пароль
     * @param email    Электронная почта
     */
    public Musician(String name, String login, String password, String email) {
        super(name, login, password, email);
    }

    @Override
    public void printInfo() {
        System.out.println("\n=== Musician Info ===");
        System.out.println("ID: " + userID);
        System.out.println("Name: " + name);
        System.out.println("Total Releases: " + releases.size());
        
        if (!releases.isEmpty()) {
            System.out.println("Releases:");
            for (Release release : releases) {
                System.out.println("  - " + release.getName() + 
                                 " (" + release.getReleaseDate() + ")" +
                                 " on " + release.getLabelName());
            }
        }
        System.out.println("=====================");
    }

    @Override
    public void deleteAccount() {
        releases.clear();
        System.out.println("Musician account deleted: " + name + " (" + userID + ")");
        System.out.println("All associated releases have been removed");
    }

    /**
     * Добавляет новый релиз в дискографию музыканта.
     * 
     * @param release Релиз для добавления
     */
    public void addRelease(Release release) {
        releases.add(release);
        System.out.println("Added release: " + release.getName() + " to " + name + "'s discography");
    }

    /**
     * Находит релиз по его идентификатору.
     * 
     * @param releaseId Идентификатор релиза
     * @return Найденный релиз или null, если не найден
     */
    public Release findRelease(String releaseId) {
        for (Release release : releases) {
            if (release.getPlaylistID().equals(releaseId)) {
                return release;
            }
        }
        return null;
    }

    /**
     * Возвращает список всех релизов музыканта.
     * 
     * @return Список релизов
     */
    public List<Release> getReleases() {
        return releases;
    }

    /**
     * Удаляет релиз по его идентификатору.
     * 
     * @param releaseId Идентификатор релиза
     * @return true если релиз был удален, false если не найден
     */
    public boolean removeRelease(String releaseId) {
        return releases.removeIf(release -> 
            release.getPlaylistID().equals(releaseId));
    }
    
    /**
     * Выводит полную дискографию музыканта.
     */
    public void printDiscography() {
        System.out.println("\n=== " + name + "'s Discography ===");
        if (releases.isEmpty()) {
            System.out.println("No releases available");
            return;
        }
        
        for (int i = 0; i < releases.size(); i++) {
            Release release = releases.get(i);
            System.out.println((i + 1) + ". " + release.getName() + 
                             " (" + release.getReleaseDate() + ")");
            System.out.println("   Label: " + release.getLabelName());
            System.out.println("   Tracks: " + release.getTracksCount());
        }
    }
}