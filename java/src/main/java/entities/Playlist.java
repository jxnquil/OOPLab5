package entities;

import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.atomic.AtomicReference;

public class Playlist {
    protected String playlistID;
    protected String name;
    protected String author;
    protected List<Track> tracks = new ArrayList<>();
    protected String lastUpdated;

    public Playlist(String name, String author) {
        this.playlistID = "PL-" + System.currentTimeMillis();
        this.name = name;
        this.author = author;
        update();
    }

    public void addTrack(Track track) {
        tracks.add(track);
        update();
    }

    public void printInfo() {
        System.out.println("\n=== PLAYLIST ===");
        System.out.println("Name: " + name);
        System.out.println("Author: " + author);
        System.out.println("Tracks: " + getTracksCount());
        System.out.println("Duration: " + getFormattedDuration());
        System.out.println("Last updated: " + lastUpdated);
        System.out.println("---------------------");

        if (!tracks.isEmpty()) {
            System.out.println("Tracklist:");
            for (int i = 0; i < tracks.size(); i++) {
                System.out.print((i + 1) + ". ");
                tracks.get(i).printInfo();
            }
        }
    }

    public int getTotalDuration() {
        int total = 0;
        for (Track track : tracks) {
            total += track.getDuration();
        }
        return total;
    }

    public String getFormattedDuration() {
        int totalSeconds = getTotalDuration();
        int minutes = totalSeconds / 60;
        int seconds = totalSeconds % 60;
        return String.format("%d:%02d", minutes, seconds);
    }

    protected void update() {
        this.lastUpdated = LocalDateTime.now().toString();
    }

    // Геттеры
    public List<Track> getTracks() { return tracks; }
    public int getTracksCount() { return tracks.size(); }
    public String getName() { return name; }
    public String getAuthor() { return author; }
    public String getPlaylistID() { return playlistID; }
    public String getLastUpdated() { return lastUpdated; }

    /** Возврат значения через вспомогательный класс: AtomicReference<Track> */
    public boolean tryFindTrackById(String trackId, AtomicReference<Track> outResult) {
        if (outResult == null) throw new IllegalArgumentException("outResult must not be null");
        if (trackId == null) { outResult.set(null); return false; }

        String id = trackId.trim();
        for (Track t : tracks) {
            if (t.getTrackID().equals(id)) {
                outResult.set(t);
                return true;
            }
        }
        outResult.set(null);
        return false;
    }
}
