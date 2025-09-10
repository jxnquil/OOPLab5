package users;

import utils.IDGenerator;

/**
 * Абстрактный класс, представляющий базового пользователя системы.
 * Содержит общие свойства и методы для всех типов пользователей.
 */
public abstract class User {
    protected String userID;
    protected String name;
    protected String login;
    protected String password;
    protected String email;

    /**
     * Конструктор для создания пользователя.
     * 
     * @param name     Полное имя пользователя
     * @param login    Уникальный логин
     * @param password Пароль
     * @param email    Электронная почта
     */
    public User(String name, String login, String password, String email) {
        this.userID = IDGenerator.generate();
        this.name = name;
        this.login = login;
        this.password = password;
        this.email = email;
    }

    /**
     * Аутентификация пользователя.
     * 
     * @param inputPassword Введенный пароль
     * @return true если пароль верный, иначе false
     */
    public boolean authenticate(String inputPassword) {
        return password.equals(inputPassword);
    }

    /**
     * Вывод информации о пользователе.
     * Может быть переопределен в дочерних классах.
     */
    public void printInfo() {
        System.out.println("=== User Information ===");
        System.out.println("ID: " + userID);
        System.out.println("Name: " + name);
        System.out.println("Login: " + login);
        System.out.println("Email: " + email);
        System.out.println("------------------------");
    }

    /**
     * Абстрактный метод для удаления аккаунта.
     * Должен быть реализован в дочерних классах.
     */
    public abstract void deleteAccount();

    // Геттеры и сеттеры
    public String getUserID() {
        return userID;
    }

    public void setUserID(String userID) {
        if (userID != null && !userID.isEmpty()) {
            this.userID = userID;
        }
    }

    public String getName() {
        return name;
    }

    public void setName(String name) {
        if (name != null && !name.isEmpty()) {
            this.name = name;
        }
    }

    public String getLogin() {
        return login;
    }

    public void setLogin(String login) {
        if (login != null && !login.isEmpty()) {
            this.login = login;
        }
    }

    public void setPassword(String password) {
        if (password != null && !password.isEmpty()) {
            this.password = password;
        }
    }

    public String getEmail() {
        return email;
    }

    public void setEmail(String email) {
        if (email != null && !email.isEmpty()) {
            this.email = email;
        }
    }
}