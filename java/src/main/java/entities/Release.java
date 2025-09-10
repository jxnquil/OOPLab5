package entities;

public class Release extends Playlist {
    private String label;
    private String copyright;
    private String releaseDate;

    public Release(String name, String artist, String label, String releaseDate) {
        super(name, artist);
        
        // Валидация входных данных
        if (label == null || label.isEmpty()) {
            throw new IllegalArgumentException("Label cannot be null or empty");
        }
        if (releaseDate == null || releaseDate.isEmpty()) {
            throw new IllegalArgumentException("Release date cannot be null or empty");
        }
        
        this.label = label;
        this.releaseDate = releaseDate;
        updateCopyright();
        update();  // Инициализация времени создания
    }

    @Override
    public void printInfo() {
        System.out.println("\n=== MUSIC RELEASE ===");
        System.out.println("Title: " + getName());
        System.out.println("Artist: " + getAuthor());
        System.out.println("Label: " + label);
        System.out.println("Release Date: " + releaseDate);
        System.out.println("Copyright: " + copyright);
        System.out.println("Tracks: " + getTracksCount());
        System.out.println("Duration: " + getFormattedDuration());
        System.out.println("Last updated: " + getLastUpdated());
        System.out.println("---------------------");
        
        // Вывод треков
        if (!getTracks().isEmpty()) {
            System.out.println("Tracklist:");
            for (int i = 0; i < getTracks().size(); i++) {
                System.out.print((i + 1) + ". ");
                getTracks().get(i).printInfo();
            }
        }
    }

    public String getLabelName() {
        return label;
    }

    public void setLabel(String label) {
        if (label != null && !label.isEmpty()) {
            this.label = label;
            updateCopyright();
            update();
        }
    }

    public String getCopyright() {
        return copyright;
    }

    public void setCopyright(String copyright) {
        if (copyright != null && !copyright.isEmpty()) {
            this.copyright = copyright;
            update();
        }
    }

    public String getReleaseDate() {
        return releaseDate;
    }

    public void setReleaseDate(String releaseDate) {
        if (releaseDate != null && !releaseDate.isEmpty()) {
            this.releaseDate = releaseDate;
            updateCopyright();
            update();
        }
    }
    
    @Override
    public void addTrack(Track track) {
        if (track.getArtist().equals(getAuthor())) {
            super.addTrack(track);
            update();
        } else {
            System.out.println("Cannot add track by " + track.getArtist() + 
                               " to release by " + getAuthor());
        }
    }
    
    public int getTotalDuration() {
        int total = 0;
        for (Track track : getTracks()) {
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
    
    private void updateCopyright() {
        try {
            int year = Integer.parseInt(releaseDate.substring(0, 4));
            this.copyright = "© " + year + " " + label;
        } catch (NumberFormatException | IndexOutOfBoundsException e) {
            this.copyright = "© " + label;
        }
    }
}