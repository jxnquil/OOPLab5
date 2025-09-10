package entities;
import java.util.ArrayList;
import java.util.List;
import users.Musician;

public class Label {
    private String labelID;
    private String name;
    private List<Musician> musicians = new ArrayList<>();

    public Label(String name) {
        this.labelID = "LBL-" + System.currentTimeMillis();
        this.name = name;
    }

    public void signMusician(Musician musician) {
        if (!musicians.contains(musician)) {
            musicians.add(musician);
            System.out.println(musician.getName() + " signed to " + name);
        }
    }

    public void createReleaseForMusician(Musician musician, String title, 
                                         List<Track> tracks, String releaseDate) {
        if (musicians.contains(musician)) {
            Release release = new Release(title, musician.getName(), name, releaseDate);
            for (Track track : tracks) {
                release.addTrack(track);
            }
            musician.addRelease(release);
            System.out.println("Release '" + title + "' created for " + musician.getName());
        } else {
            System.out.println("Musician not signed to label");
        }
    }

    public String getLabelID() {
        return labelID;
    }

    public String getName() {
        return name;
    }
    
    @Override
    public String toString() {
        return name + " (ID: " + labelID + ")";
    }
}