package users;

import entities.Playlist;
import java.util.ArrayList;
import java.util.List;

/**
 * Класс, представляющий слушателя музыкальной платформы.
 * Наследуется от базового класса User и добавляет функциональность работы с плейлистами.
 */
public class Listener extends User {
    private List<Playlist> playlists = new ArrayList<>();

    /**
     * Конструктор слушателя.
     * При создании автоматически создается плейлист "My Playlist".
     * 
     * @param name     Имя слушателя
     * @param login    Логин
     * @param password Пароль
     * @param email    Электронная почта
     */
    public Listener(String name, String login, String password, String email) {
        super(name, login, password, email);
        createPlaylist("My Playlist");
    }

    @Override
    public void printInfo() {
        System.out.println("\n=== Listener Info ===");
        System.out.println("ID: " + userID);
        System.out.println("Name: " + name);
        System.out.println("Login: " + login);
        System.out.println("Email: " + email);
        System.out.println("Playlists: " + playlists.size());
        
        for (Playlist playlist : playlists) {
            System.out.println("  - " + playlist.getName() + " (ID: " + playlist.getPlaylistID() + ")");
        }
        System.out.println("======================");
    }

    @Override
    public void deleteAccount() {
        playlists.clear();
        System.out.println("Account deleted: " + name + " (" + userID + ")");
    }

    /**
     * Создает новый плейлист и добавляет его в коллекцию слушателя.
     * 
     * @param name Название плейлиста
     */
    public void createPlaylist(String name) {
        playlists.add(new Playlist(name, this.name));
        System.out.println("Playlist created: " + name);
    }

    /**
     * Добавляет существующий плейлист в коллекцию слушателя.
     * 
     * @param playlist Плейлист для добавления
     */
    public void addPlaylist(Playlist playlist) {
        playlists.add(playlist);
        System.out.println("Playlist added: " + playlist.getName());
    }

    /**
     * Удаляет плейлист по его идентификатору.
     * 
     * @param playlistId Идентификатор плейлиста
     */
    public void removePlaylist(String playlistId) {
        boolean removed = playlists.removeIf(playlist -> 
            playlist.getPlaylistID().equals(playlistId));
        
        if (removed) {
            System.out.println("Playlist removed");
        } else {
            System.out.println("Playlist not found");
        }
    }

    /**
     * Находит плейлист по его идентификатору.
     * 
     * @param playlistId Идентификатор плейлиста
     * @return Найденный плейлист или null, если не найден
     */
    public Playlist findPlaylist(String playlistId) {
        for (Playlist playlist : playlists) {
            if (playlist.getPlaylistID().equals(playlistId)) {
                return playlist;
            }
        }
        return null;
    }

    /**
     * Возвращает список всех плейлистов слушателя.
     * 
     * @return Список плейлистов
     */
    public List<Playlist> getPlaylists() {
        return playlists;
    }
}