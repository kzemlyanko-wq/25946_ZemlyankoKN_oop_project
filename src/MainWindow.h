#pragma once
#include <QMainWindow>
#include <QStringList>
#include "System.h"
#include "DB.h"

class QTabWidget;
class QTableWidget;
class QLineEdit;

class MainWindow : public QMainWindow {
    System& system;
    DB& db;
    QTabWidget* tabs;
    QTableWidget* students;
    QLineEdit* student_search;
    QTableWidget* projects;
    QLineEdit* project_search;
    QTableWidget* teams;
    QLineEdit* team_search;
    QTableWidget* tasks;
    QLineEdit* task_search;
    QTableWidget* results;
    QLineEdit* result_search;

    QTableWidget* addTable(const QString& name, const QStringList& headers);
    void studentControls();
    void showStudents();
    int selectedStudentId() const;
    void addStudent();
    void editStudent();
    void removeStudent();
    void saveChanges();
    void projectControls();
    void showProjects();
    int selectedProjectId() const;
    void addProject();
    void editProject();
    void removeProject();
    void teamControls();
    void showTeams();
    int selectedTeamId() const;
    void addTeam();
    void editTeam();
    void removeTeam();
    void taskControls();
    void showTasks();
    int selectedTaskId() const;
    void addTask();
    void editTask();
    void removeTask();
    void resultControls();
    void showResults();
    int selectedResultId() const;
    void editResult();

public:
    MainWindow(System& system, DB& db);
    void refresh();
};
