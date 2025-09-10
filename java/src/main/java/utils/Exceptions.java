package utils;

public final class Exceptions {
    private Exceptions() {}

    public static class NotSignedException extends Exception {
        public NotSignedException(String message) { super(message); }
    }

    public static class TrackNotFoundException extends Exception {
        public TrackNotFoundException(String id) { super("Track not found: " + id); }
    }

    public static class InvalidDurationException extends IllegalArgumentException {
        public InvalidDurationException(int seconds) {
            super("Invalid duration (seconds): " + seconds);
        }
    }
}
