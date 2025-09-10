package users;

import entities.Label;

public class Admin extends User {
    public Admin(String name, String login, String password, String email) {
        super(name, login, password, email);
    }

    @Override
    public void printInfo() {
        System.out.println("\n=== Admin Info ===");
        System.out.println("ID: " + userID);
        System.out.println("Name: " + name);
        System.out.println("Role: System Administrator");
        System.out.println("===================");
    }

    @Override
    public void deleteAccount() {
        System.out.println("Admin account deleted: " + name + " (" + userID + ")");
        System.out.println("Warning: This action removed administrative privileges");
    }

    public Label createLabel(String name) {
        Label label = new Label(name);
        System.out.println("Created label: " + name);
        return label;
    }

    public void banUser(User user, String reason) {
        System.out.println("User " + user.getName() + " (" + user.getUserID() + ") has been banned");
        System.out.println("Reason: " + reason);
    }

    public void unbanUser(User user) {
        System.out.println("User " + user.getName() + " (" + user.getUserID() + ") has been unbanned");
    }
}