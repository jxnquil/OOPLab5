#pragma once
#include <stdexcept>
#include <string>

class MusicPlatformException : public std::runtime_error {
public:
    explicit MusicPlatformException(const std::string& message)
        : std::runtime_error(message) {}
};

class UserNotFoundException : public MusicPlatformException {
public:
    explicit UserNotFoundException(const std::string& userID)
        : MusicPlatformException("User not found: " + userID) {
    }
};

class TrackNotFoundException : public MusicPlatformException {
public:
    explicit TrackNotFoundException(const std::string& trackID)
        : MusicPlatformException("Track not found: " + trackID) {
    }
};

class PlaylistNotFoundException : public MusicPlatformException {
public:
    explicit PlaylistNotFoundException(const std::string& playlistID)
        : MusicPlatformException("Playlist not found: " + playlistID) {
    }
};

class InvalidOperationException : public MusicPlatformException {
public:
    explicit InvalidOperationException(const std::string& operation)
        : MusicPlatformException("Invalid operation: " + operation) {
    }
};

class AuthenticationException : public MusicPlatformException {
public:
    explicit AuthenticationException(const std::string& message)
        : MusicPlatformException("Authentication failed: " + message) {
    }
};