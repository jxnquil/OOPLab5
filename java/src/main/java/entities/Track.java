package entities;

public class Track {
    private String trackID;
    private String title;
    private String artist;
    private int duration;
    private static int totalCreated = 0; // сколько объектов Track создано

    public Track(String title, String artist, int duration) {
        this.trackID = "TRK-" + System.currentTimeMillis();
        this.title = title;
        this.artist = artist;
        this.duration = duration;
        totalCreated++;
    }

    public void printInfo() {
        System.out.print(title + " - " + artist + " [" + formatDuration(duration) + "]");
    }

    private String formatDuration(int seconds) {
        int mins = seconds / 60;
        int secs = seconds % 60;
        return String.format("%d:%02d", mins, secs);
    }

    public String getArtist() {
        return artist;
    }

    public String getTitle() {
        return title;
    }

    public String getTrackID() {
        return trackID;
    }

    public int getDuration() {
        return duration;
    }

    public Track setTitle(String title) {
        this.title = title;   
        return this;          
    }

    public Track setArtist(String artist) {
        this.artist = artist; 
        return this;          
    }

    public static int getTotalCreated() {
        return totalCreated;
    }

    public static String humanizeDuration(int seconds) {
        int m = seconds / 60, s = seconds % 60;
        return String.format("%d:%02d", m, s);
    }

}
