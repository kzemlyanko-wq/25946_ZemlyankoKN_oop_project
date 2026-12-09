#include "MainWindow.h"
#include <QTabWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QSizePolicy>
#include <QVBoxLayout>
#include <QStatusBar>
#include <QHBoxLayout>
#include <QPushButton>
#include <QAbstractButton>
#include <QLineEdit>
#include <QDialog>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QSpinBox>
#include <QDateEdit>
#include <QComboBox>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QtGlobal>
#include <QLabel>
#include <QListWidget>
#include <algorithm>
#include <QMessageBox>
#include <limits>

static QString text(const std::string& value) {
    return QString::fromStdString(value);
}

static void addRow(QTableWidget* table, const QStringList& values) {
    int row = table->rowCount();
    table->insertRow(row);
    for (int i = 0; i < table->columnCount(); i++) {
        QTableWidgetItem* item = new QTableWidgetItem(values[i]);
        item->setTextAlignment(i == 0 ? Qt::Alignment(Qt::AlignCenter) : Qt::Alignment(Qt::AlignLeft | Qt::AlignVCenter));
        item->setToolTip(QStringLiteral("<qt>%1</qt>").arg(values[i].toHtmlEscaped().replace("\n", "<br>")));
        table->setItem(row, i, item);
    }
}

static void setupControls(QHBoxLayout* controls) {
    controls->setSpacing(8);
    for (int i = 0; i < controls->count(); i++) {
        QWidget* widget = controls->itemAt(i)->widget();
        if (widget != nullptr) {
            widget->setMinimumHeight(30);
            if (qobject_cast<QPushButton*>(widget) != nullptr) {
                widget->setMinimumWidth(120);
            }
        }
    }
}

static void setupForm(QFormLayout& layout) {
    layout.setContentsMargins(16, 16, 16, 16);
    layout.setHorizontalSpacing(12);
    layout.setVerticalSpacing(10);
    layout.setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    layout.setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    layout.setFormAlignment(Qt::AlignTop | Qt::AlignLeft);
}

static void setupFormButtons(QDialogButtonBox& buttons) {
    for (QAbstractButton* button : buttons.buttons()) {
        button->setMinimumSize(120, 30);
    }
}

static void setupCombo(QComboBox& combo) {
    combo.setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    combo.setMinimumContentsLength(16);
    combo.setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    combo.setMinimumHeight(30);
    QObject::connect(&combo, &QComboBox::currentTextChanged, &combo, [&combo](const QString& value) {
        combo.setToolTip(QStringLiteral("<qt>%1</qt>").arg(value.toHtmlEscaped()));
    });
}

MainWindow::MainWindow(System& system, DB& db) : system(system), db(db) {
    this->setWindowTitle(QStringLiteral("Система управления студенческими проектами"));
    this->resize(1100, 650);
    this->tabs = new QTabWidget(this);
    this->setCentralWidget(this->tabs);

    this->students = addTable(QStringLiteral("Студенты"), {"ID", QStringLiteral("ФИО"), QStringLiteral("Группа")});
    this->studentControls();
    this->projects = addTable(QStringLiteral("Проекты"), {"ID", QStringLiteral("Название"), QStringLiteral("Описание"), QStringLiteral("Срок"), QStringLiteral("Статус")});
    this->projectControls();
    this->teams = addTable(QStringLiteral("Команды"), {"ID", QStringLiteral("Проект"), QStringLiteral("Название"), QStringLiteral("Участники"), QStringLiteral("Руководитель")});
    this->teamControls();
    this->tasks = addTable(QStringLiteral("Задачи"), {"ID", QStringLiteral("Проект"), QStringLiteral("Название"), QStringLiteral("Описание"), QStringLiteral("Срок"), QStringLiteral("Статус"), QStringLiteral("Тип"), QStringLiteral("Исполнители")});
    this->taskControls();
    this->results = addTable(QStringLiteral("Результаты"), {QStringLiteral("ID проекта"), QStringLiteral("Название"), QStringLiteral("Статус"), QStringLiteral("Задач выполнено"), QStringLiteral("Прогресс"), QStringLiteral("Результат")});
    this->resultControls();

    this->refresh();
}

QTableWidget* MainWindow::addTable(const QString& name, const QStringList& headers) {
    QWidget* page = new QWidget(this->tabs);
    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->setContentsMargins(12, 12, 12, 12);
    layout->setSpacing(10);
    QTableWidget* table = new QTableWidget(page);
    table->setColumnCount(static_cast<int>(headers.size()));
    table->setHorizontalHeaderLabels(headers);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->hide();
    table->setWordWrap(true);
    table->setTextElideMode(Qt::ElideRight);
    table->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    table->horizontalHeader()->setStretchLastSection(false);
    table->horizontalHeader()->setMinimumSectionSize(56);
    table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    table->horizontalHeader()->setMinimumHeight(32);
    table->horizontalHeaderItem(0)->setTextAlignment(Qt::AlignCenter);
    table->verticalHeader()->setMinimumSectionSize(36);
    table->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    layout->addWidget(table);
    this->tabs->addTab(page, name);
    return table;
}

void MainWindow::studentControls() {
    QWidget* page = this->students->parentWidget();
    QVBoxLayout* layout = static_cast<QVBoxLayout*>(page->layout());
    QHBoxLayout* controls = new QHBoxLayout;
    QPushButton* add = new QPushButton(QStringLiteral("Добавить"), page);
    QPushButton* edit = new QPushButton(QStringLiteral("Редактировать"), page);
    QPushButton* remove = new QPushButton(QStringLiteral("Удалить"), page);
    this->student_search = new QLineEdit(page);
    this->student_search->setPlaceholderText(QStringLiteral("Поиск по ID, ФИО или группе"));
    this->student_search->setClearButtonEnabled(true);
    controls->addWidget(add);
    controls->addWidget(edit);
    controls->addWidget(remove);
    controls->addWidget(this->student_search, 1);
    setupControls(controls);
    layout->insertLayout(0, controls);
    this->students->setColumnWidth(0, 64);
    this->students->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    this->students->setColumnWidth(2, 150);

    connect(add, &QPushButton::clicked, this, &MainWindow::addStudent);
    connect(edit, &QPushButton::clicked, this, &MainWindow::editStudent);
    connect(remove, &QPushButton::clicked, this, &MainWindow::removeStudent);
    connect(this->student_search, &QLineEdit::textChanged, this, &MainWindow::showStudents);
    connect(this->students, &QTableWidget::cellDoubleClicked, this, &MainWindow::editStudent);
}

static bool studentDialog(QWidget* parent, const System& system, int& id, QString& name, QString& group, bool edit) {
    QDialog dialog(parent);
    dialog.setWindowTitle(edit ? QStringLiteral("Редактирование студента") : QStringLiteral("Добавление студента"));
    dialog.resize(560, 220);
    QFormLayout layout(&dialog);
    setupForm(layout);
    QSpinBox id_input(&dialog);
    id_input.setRange(1, std::numeric_limits<int>::max());
    id_input.setValue(id);
    id_input.setReadOnly(edit);
    id_input.setMinimumHeight(30);
    QLineEdit name_input(name, &dialog);
    name_input.setMinimumHeight(30);
    QLineEdit group_input(group, &dialog);
    group_input.setMinimumHeight(30);
    layout.addRow("ID", &id_input);
    layout.addRow(QStringLiteral("ФИО"), &name_input);
    layout.addRow(QStringLiteral("Группа"), &group_input);
    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons.button(QDialogButtonBox::Ok)->setText(QStringLiteral("Сохранить"));
    buttons.button(QDialogButtonBox::Cancel)->setText(QStringLiteral("Отмена"));
    setupFormButtons(buttons);
    layout.addRow(&buttons);
    QObject::connect(&buttons, &QDialogButtonBox::accepted, &dialog, [&]() {
        if (name_input.text().trimmed().isEmpty() || group_input.text().trimmed().isEmpty()) {
            QMessageBox::warning(&dialog, QStringLiteral("Ошибка"), QStringLiteral("Заполните ФИО и группу."));
            return;
        }
        if (!edit && system.findStudent(id_input.value()) != nullptr) {
            QMessageBox::warning(&dialog, QStringLiteral("Ошибка"), QStringLiteral("Студент с таким ID уже существует."));
            return;
        }
        dialog.accept();
    });
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }
    id = id_input.value();
    name = name_input.text().trimmed();
    group = group_input.text().trimmed();
    return true;
}

void MainWindow::showStudents() {
    this->students->setRowCount(0);
    QString search = this->student_search->text().trimmed();
    for (const Student& student : this->system.getStudents()) {
        QString id = QString::number(student.getId());
        QString name = text(student.getName());
        QString group = text(student.getGroup());
        if (search.isEmpty() || id.contains(search) || name.contains(search, Qt::CaseInsensitive) || group.contains(search, Qt::CaseInsensitive)) {
            addRow(this->students, {id, name, group});
        }
    }
}

int MainWindow::selectedStudentId() const {
    QList<QTableWidgetItem*> selected = this->students->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::information(this->students, QStringLiteral("Студенты"), QStringLiteral("Выберите студента в таблице."));
        return 0;
    }
    return this->students->item(selected.first()->row(), 0)->text().toInt();
}

void MainWindow::addStudent() {
    int id = 1;
    while (this->system.findStudent(id) != nullptr && id < std::numeric_limits<int>::max()) {
        id++;
    }
    QString name, group;
    if (!studentDialog(this, this->system, id, name, group, false)) {
        return;
    }
    if (!this->system.addStudent(Student(id, name.toStdString(), group.toStdString()))) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"), QStringLiteral("Не удалось добавить студента."));
        return;
    }
    this->saveChanges();
}

void MainWindow::editStudent() {
    int id = this->selectedStudentId();
    const Student* student = this->system.findStudent(id);
    if (student == nullptr) {
        return;
    }
    QString name = text(student->getName());
    QString group = text(student->getGroup());
    if (studentDialog(this, this->system, id, name, group, true)) {
        this->system.updateStudent(id, name.toStdString(), group.toStdString());
        this->saveChanges();
    }
}

void MainWindow::removeStudent() {
    int id = this->selectedStudentId();
    if (id == 0) {
        return;
    }
    if (QMessageBox::question(this, QStringLiteral("Удаление студента"), QStringLiteral("Удалить студента? Он также будет удалён из команд и задач."), QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes) {
        this->system.removeStudent(id);
        this->saveChanges();
    }
}

void MainWindow::saveChanges() {
    if (this->db.save(this->system)) {
        this->refresh();
        return;
    }
    // restore previous data if saving fails
    if (this->db.load(this->system)) {
        this->refresh();
        QMessageBox::critical(this, QStringLiteral("Ошибка"), QStringLiteral("Не удалось сохранить изменения. Предыдущие данные восстановлены из базы."));
    }
    else {
        // disable editing if reloading fails
        this->tabs->setEnabled(false);
        this->statusBar()->showMessage(QStringLiteral("Ошибка базы данных. Перезапустите приложение."));
        QMessageBox::critical(this, QStringLiteral("Ошибка"), QStringLiteral("Не удалось сохранить изменения и перечитать базу. Дальнейшее редактирование отключено. Перезапустите приложение."));
    }
}

void MainWindow::projectControls() {
    QWidget* page = this->projects->parentWidget();
    QVBoxLayout* layout = static_cast<QVBoxLayout*>(page->layout());
    QHBoxLayout* controls = new QHBoxLayout;
    QPushButton* add = new QPushButton(QStringLiteral("Добавить"), page);
    QPushButton* edit = new QPushButton(QStringLiteral("Редактировать"), page);
    QPushButton* remove = new QPushButton(QStringLiteral("Удалить"), page);
    this->project_search = new QLineEdit(page);
    this->project_search->setPlaceholderText(QStringLiteral("Поиск проекта"));
    this->project_search->setClearButtonEnabled(true);
    controls->addWidget(add);
    controls->addWidget(edit);
    controls->addWidget(remove);
    controls->addWidget(this->project_search, 1);
    setupControls(controls);
    layout->insertLayout(0, controls);
    this->projects->setColumnWidth(0, 64);
    this->projects->setColumnWidth(1, 260);
    this->projects->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    this->projects->setColumnWidth(3, 115);
    this->projects->setColumnWidth(4, 125);

    connect(add, &QPushButton::clicked, this, &MainWindow::addProject);
    connect(edit, &QPushButton::clicked, this, &MainWindow::editProject);
    connect(remove, &QPushButton::clicked, this, &MainWindow::removeProject);
    connect(this->project_search, &QLineEdit::textChanged, this, &MainWindow::showProjects);
    connect(this->projects, &QTableWidget::cellDoubleClicked, this, &MainWindow::editProject);
}

static bool projectDialog(QWidget* parent, const System& system, int& id, QString& name, QString& description, QString& deadline, QString& status, bool edit) {
    QDialog dialog(parent);
    dialog.setWindowTitle(edit ? QStringLiteral("Редактирование проекта") : QStringLiteral("Добавление проекта"));
    dialog.resize(560, 340);
    QFormLayout layout(&dialog);
    setupForm(layout);
    QSpinBox id_input(&dialog);
    id_input.setRange(1, std::numeric_limits<int>::max());
    id_input.setValue(id);
    id_input.setReadOnly(edit);
    id_input.setMinimumHeight(30);
    QLineEdit name_input(name, &dialog);
    name_input.setMinimumHeight(30);
    QPlainTextEdit description_input(description, &dialog);
    description_input.setMinimumHeight(80);
    QDateEdit deadline_input(&dialog);
    deadline_input.setMinimumHeight(30);
    deadline_input.setCalendarPopup(true);
    deadline_input.setDisplayFormat("yyyy-MM-dd");
    deadline_input.setDateRange(QDate(1, 1, 1), QDate(9999, 12, 31));
    QDate date = QDate::fromString(deadline, Qt::ISODate);
    bool invalid_date = edit && (!date.isValid() || date.toString(Qt::ISODate) != deadline);
    deadline_input.setDate(date.isValid() && !invalid_date ? date : QDate::currentDate());
    QComboBox status_input(&dialog);
    setupCombo(status_input);
    status_input.addItems({"New", "In progress", "Done"});
    status_input.setCurrentText(status);
    layout.addRow("ID", &id_input);
    layout.addRow(QStringLiteral("Название"), &name_input);
    layout.addRow(QStringLiteral("Описание"), &description_input);
    layout.addRow(QStringLiteral("Срок"), &deadline_input);
    QLabel date_warning(&dialog);
    if (invalid_date) {
        date_warning.setText(QStringLiteral("Некорректный прежний срок: %1. При сохранении будет установлен выбранный срок.").arg(deadline));
        date_warning.setTextFormat(Qt::PlainText);
        date_warning.setWordWrap(true);
        layout.addRow(&date_warning);
    }
    else {
        date_warning.hide();
    }
    layout.addRow(QStringLiteral("Статус"), &status_input);
    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons.button(QDialogButtonBox::Ok)->setText(QStringLiteral("Сохранить"));
    buttons.button(QDialogButtonBox::Cancel)->setText(QStringLiteral("Отмена"));
    setupFormButtons(buttons);
    layout.addRow(&buttons);
    QObject::connect(&buttons, &QDialogButtonBox::accepted, &dialog, [&]() {
        if (name_input.text().trimmed().isEmpty()) {
            QMessageBox::warning(&dialog, QStringLiteral("Ошибка"), QStringLiteral("Введите название проекта."));
            return;
        }
        if (!edit && system.findProject(id_input.value()) != nullptr) {
            QMessageBox::warning(&dialog, QStringLiteral("Ошибка"), QStringLiteral("Проект с таким ID уже существует."));
            return;
        }
        dialog.accept();
    });
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }
    id = id_input.value();
    name = name_input.text().trimmed();
    description = description_input.toPlainText();
    deadline = deadline_input.date().toString(Qt::ISODate);
    status = status_input.currentText();
    return true;
}

void MainWindow::showProjects() {
    this->projects->setRowCount(0);
    QString search = this->project_search->text().trimmed();
    for (const Project& project : this->system.getProjects()) {
        QString id = QString::number(project.getId());
        QString name = text(project.getName());
        QString description = text(project.getDescription());
        QString deadline = text(project.getDeadline());
        QString status = text(project.getStatus());
        if (search.isEmpty() || id.contains(search) || name.contains(search, Qt::CaseInsensitive) || description.contains(search, Qt::CaseInsensitive) || deadline.contains(search) || status.contains(search, Qt::CaseInsensitive)) {
            addRow(this->projects, {id, name, description, deadline, status});
        }
    }
}

int MainWindow::selectedProjectId() const {
    QList<QTableWidgetItem*> selected = this->projects->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::information(this->projects, QStringLiteral("Проекты"), QStringLiteral("Выберите проект в таблице."));
        return 0;
    }
    return this->projects->item(selected.first()->row(), 0)->text().toInt();
}

void MainWindow::addProject() {
    int id = 1;
    while (this->system.findProject(id) != nullptr && id < std::numeric_limits<int>::max()) {
        id++;
    }
    QString name, description;
    QString deadline = QDate::currentDate().toString(Qt::ISODate);
    QString status = "New";
    if (!projectDialog(this, this->system, id, name, description, deadline, status, false)) {
        return;
    }
    Project project(id, name.toStdString(), description.toStdString(), deadline.toStdString());
    if (!project.setStatus(status.toStdString()) || !this->system.addProject(project)) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"), QStringLiteral("Не удалось добавить проект."));
        return;
    }
    this->saveChanges();
}

void MainWindow::editProject() {
    int id = this->selectedProjectId();
    const Project* project = this->system.findProject(id);
    if (project == nullptr) {
        return;
    }
    QString name = text(project->getName());
    QString description = text(project->getDescription());
    QString deadline = text(project->getDeadline());
    QString status = text(project->getStatus());
    if (projectDialog(this, this->system, id, name, description, deadline, status, true)) {
        this->system.updateProject(id, name.toStdString(), description.toStdString(), deadline.toStdString());
        this->system.setProjectStatus(id, status.toStdString());
        this->saveChanges();
    }
}

void MainWindow::removeProject() {
    int id = this->selectedProjectId();
    if (id == 0) {
        return;
    }
    if (QMessageBox::question(this, QStringLiteral("Удаление проекта"), QStringLiteral("Удалить проект? Его команды, задачи и результат также будут удалены. Студенты останутся в системе."), QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes) {
        this->system.removeProject(id);
        this->saveChanges();
    }
}

void MainWindow::teamControls() {
    QWidget* page = this->teams->parentWidget();
    QVBoxLayout* layout = static_cast<QVBoxLayout*>(page->layout());
    QHBoxLayout* controls = new QHBoxLayout;
    QPushButton* add = new QPushButton(QStringLiteral("Добавить"), page);
    QPushButton* edit = new QPushButton(QStringLiteral("Редактировать"), page);
    QPushButton* remove = new QPushButton(QStringLiteral("Удалить"), page);
    this->team_search = new QLineEdit(page);
    this->team_search->setPlaceholderText(QStringLiteral("Поиск команды"));
    this->team_search->setClearButtonEnabled(true);
    controls->addWidget(add);
    controls->addWidget(edit);
    controls->addWidget(remove);
    controls->addWidget(this->team_search, 1);
    setupControls(controls);
    layout->insertLayout(0, controls);
    this->teams->setColumnWidth(0, 64);
    this->teams->setColumnWidth(1, 250);
    this->teams->setColumnWidth(2, 175);
    this->teams->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    this->teams->setColumnWidth(4, 235);

    connect(add, &QPushButton::clicked, this, &MainWindow::addTeam);
    connect(edit, &QPushButton::clicked, this, &MainWindow::editTeam);
    connect(remove, &QPushButton::clicked, this, &MainWindow::removeTeam);
    connect(this->team_search, &QLineEdit::textChanged, this, &MainWindow::showTeams);
    connect(this->teams, &QTableWidget::cellDoubleClicked, this, &MainWindow::editTeam);
}

static QString studentLabel(const Student& student) {
    return QString::number(student.getId()) + " - " + text(student.getName()) + " (" + text(student.getGroup()) + ")";
}

static bool teamDialog(QWidget* parent, const System& system, int& id, int& project_id, QString& name, std::vector<int>& student_ids, int& leader_id, bool edit) {
    QDialog dialog(parent);
    dialog.setWindowTitle(edit ? QStringLiteral("Редактирование команды") : QStringLiteral("Добавление команды"));
    dialog.resize(560, 420);
    QFormLayout layout(&dialog);
    setupForm(layout);
    QSpinBox id_input(&dialog);
    id_input.setRange(1, std::numeric_limits<int>::max());
    id_input.setValue(id);
    id_input.setReadOnly(edit);
    id_input.setMinimumHeight(30);
    QComboBox project_input(&dialog);
    setupCombo(project_input);
    for (const Project& project : system.getProjects()) {
        project_input.addItem(QString::number(project.getId()) + " - " + text(project.getName()), project.getId());
    }
    if (edit) {
        project_input.setCurrentIndex(project_input.findData(project_id));
        project_input.setEnabled(false);
    }
    QLineEdit name_input(name, &dialog);
    name_input.setMinimumHeight(30);
    QListWidget members(&dialog);
    members.setMinimumHeight(120);
    members.setWordWrap(true);
    for (const Student& student : system.getStudents()) {
        QListWidgetItem* item = new QListWidgetItem(studentLabel(student), &members);
        item->setData(Qt::UserRole, student.getId());
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(std::find(student_ids.begin(), student_ids.end(), student.getId()) != student_ids.end() ? Qt::Checked : Qt::Unchecked);
    }
    QComboBox leader_input(&dialog);
    setupCombo(leader_input);
    // show only selected members as possible leaders
    auto showLeaders = [&]() {
        int leader = leader_input.currentData().toInt();
        leader_input.clear();
        leader_input.addItem(QStringLiteral("Нет"), 0);
        for (int i = 0; i < members.count(); i++) {
            QListWidgetItem* item = members.item(i);
            if (item->checkState() == Qt::Checked) {
                leader_input.addItem(item->text(), item->data(Qt::UserRole));
            }
        }
        int index = leader_input.findData(leader);
        leader_input.setCurrentIndex(index == -1 ? 0 : index);
    };
    showLeaders();
    int index = leader_input.findData(leader_id);
    leader_input.setCurrentIndex(index == -1 ? 0 : index);
    QObject::connect(&members, &QListWidget::itemChanged, &dialog, showLeaders);
    layout.addRow("ID", &id_input);
    layout.addRow(QStringLiteral("Проект"), &project_input);
    layout.addRow(QStringLiteral("Название"), &name_input);
    layout.addRow(QStringLiteral("Участники"), &members);
    layout.addRow(QStringLiteral("Руководитель"), &leader_input);
    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons.button(QDialogButtonBox::Ok)->setText(QStringLiteral("Сохранить"));
    buttons.button(QDialogButtonBox::Cancel)->setText(QStringLiteral("Отмена"));
    setupFormButtons(buttons);
    layout.addRow(&buttons);
    QObject::connect(&buttons, &QDialogButtonBox::accepted, &dialog, [&]() {
        if (name_input.text().trimmed().isEmpty() || project_input.currentIndex() == -1) {
            QMessageBox::warning(&dialog, QStringLiteral("Ошибка"), QStringLiteral("Выберите проект и введите название команды."));
            return;
        }
        if (!edit && system.findTeam(id_input.value()) != nullptr) {
            QMessageBox::warning(&dialog, QStringLiteral("Ошибка"), QStringLiteral("Команда с таким ID уже существует."));
            return;
        }
        dialog.accept();
    });
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }
    id = id_input.value();
    project_id = project_input.currentData().toInt();
    name = name_input.text().trimmed();
    student_ids.clear();
    for (int i = 0; i < members.count(); i++) {
        QListWidgetItem* item = members.item(i);
        if (item->checkState() == Qt::Checked) {
            student_ids.push_back(item->data(Qt::UserRole).toInt());
        }
    }
    leader_id = leader_input.currentData().toInt();
    return true;
}

void MainWindow::showTeams() {
    this->teams->setRowCount(0);
    QString search = this->team_search->text().trimmed();
    for (const Team& team : this->system.getTeams()) {
        QString id = QString::number(team.getId());
        const Project* project = this->system.findProject(team.getProjectId());
        QString project_name = QString::number(team.getProjectId());
        if (project != nullptr) {
            project_name += " - " + text(project->getName());
        }
        QString name = text(team.getName());
        QStringList members;
        for (int student_id : team.getStudentIds()) {
            const Student* student = this->system.findStudent(student_id);
            if (student != nullptr) {
                members.append(studentLabel(*student));
            }
        }
        QString student_names = members.join("; ");
        const Student* student = this->system.findStudent(team.getLeaderId());
        QString leader = student == nullptr ? QStringLiteral("Нет") : studentLabel(*student);
        if (search.isEmpty() || id.contains(search) || project_name.contains(search, Qt::CaseInsensitive) || name.contains(search, Qt::CaseInsensitive) || student_names.contains(search, Qt::CaseInsensitive) || leader.contains(search, Qt::CaseInsensitive)) {
            addRow(this->teams, {id, project_name, name, student_names, leader});
        }
    }
}

int MainWindow::selectedTeamId() const {
    QList<QTableWidgetItem*> selected = this->teams->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::information(this->teams, QStringLiteral("Команды"), QStringLiteral("Выберите команду в таблице."));
        return 0;
    }
    return this->teams->item(selected.first()->row(), 0)->text().toInt();
}

void MainWindow::addTeam() {
    if (this->system.getProjects().empty()) {
        QMessageBox::information(this, QStringLiteral("Команды"), QStringLiteral("Сначала добавьте проект."));
        return;
    }
    int id = 1;
    while (this->system.findTeam(id) != nullptr && id < std::numeric_limits<int>::max()) {
        id++;
    }
    int project_id = 0, leader_id = 0;
    QString name;
    std::vector<int> student_ids;
    if (!teamDialog(this, this->system, id, project_id, name, student_ids, leader_id, false)) {
        return;
    }
    Team team(id, project_id, name.toStdString());
    for (int student_id : student_ids) {
        team.addStudent(student_id);
    }
    team.setLeader(leader_id);
    if (!this->system.addTeam(team)) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"), QStringLiteral("Не удалось добавить команду."));
        return;
    }
    this->saveChanges();
}

void MainWindow::editTeam() {
    int id = this->selectedTeamId();
    const Team* team = this->system.findTeam(id);
    if (team == nullptr) {
        return;
    }
    int project_id = team->getProjectId();
    int leader_id = team->getLeaderId();
    QString name = text(team->getName());
    std::vector<int> old_ids = team->getStudentIds();
    std::vector<int> student_ids = old_ids;
    if (!teamDialog(this, this->system, id, project_id, name, student_ids, leader_id, true)) {
        return;
    }
    this->system.updateTeam(id, name.toStdString());
    for (int student_id : student_ids) {
        this->system.addTeamStudent(id, student_id);
    }
    for (int student_id : old_ids) {
        if (std::find(student_ids.begin(), student_ids.end(), student_id) == student_ids.end()) {
            this->system.removeTeamStudent(id, student_id);
        }
    }
    this->system.setTeamLeader(id, leader_id);
    this->saveChanges();
}

void MainWindow::removeTeam() {
    int id = this->selectedTeamId();
    if (id == 0) {
        return;
    }
    if (QMessageBox::question(this, QStringLiteral("Удаление команды"), QStringLiteral("Удалить команду? Студенты и проект останутся в системе. Назначения студентов, покинувших проект, будут сняты."), QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes) {
        this->system.removeTeam(id);
        this->saveChanges();
    }
}

void MainWindow::taskControls() {
    QWidget* page = this->tasks->parentWidget();
    QVBoxLayout* layout = static_cast<QVBoxLayout*>(page->layout());
    QHBoxLayout* controls = new QHBoxLayout;
    QPushButton* add = new QPushButton(QStringLiteral("Добавить"), page);
    QPushButton* edit = new QPushButton(QStringLiteral("Редактировать"), page);
    QPushButton* remove = new QPushButton(QStringLiteral("Удалить"), page);
    this->task_search = new QLineEdit(page);
    this->task_search->setPlaceholderText(QStringLiteral("Поиск задачи"));
    this->task_search->setClearButtonEnabled(true);
    controls->addWidget(add);
    controls->addWidget(edit);
    controls->addWidget(remove);
    controls->addWidget(this->task_search, 1);
    setupControls(controls);
    layout->insertLayout(0, controls);
    this->tasks->setColumnWidth(0, 64);
    this->tasks->setColumnWidth(1, 175);
    this->tasks->setColumnWidth(2, 145);
    this->tasks->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    this->tasks->setColumnWidth(4, 108);
    this->tasks->setColumnWidth(5, 112);
    this->tasks->setColumnWidth(6, 140);
    this->tasks->horizontalHeader()->setSectionResizeMode(7, QHeaderView::Stretch);

    connect(add, &QPushButton::clicked, this, &MainWindow::addTask);
    connect(edit, &QPushButton::clicked, this, &MainWindow::editTask);
    connect(remove, &QPushButton::clicked, this, &MainWindow::removeTask);
    connect(this->task_search, &QLineEdit::textChanged, this, &MainWindow::showTasks);
    connect(this->tasks, &QTableWidget::cellDoubleClicked, this, &MainWindow::editTask);
}

static bool taskDialog(QWidget* parent, const System& system, int& id, int& project_id, QString& name, QString& description, QString& deadline, QString& status, QString& type, std::vector<int>& student_ids, bool edit) {
    QDialog dialog(parent);
    dialog.setWindowTitle(edit ? QStringLiteral("Редактирование задачи") : QStringLiteral("Добавление задачи"));
    dialog.resize(560, 540);
    QFormLayout layout(&dialog);
    setupForm(layout);
    QSpinBox id_input(&dialog);
    id_input.setRange(1, std::numeric_limits<int>::max());
    id_input.setValue(id);
    id_input.setReadOnly(edit);
    id_input.setMinimumHeight(30);
    QComboBox project_input(&dialog);
    setupCombo(project_input);
    for (const Project& project : system.getProjects()) {
        project_input.addItem(QString::number(project.getId()) + " - " + text(project.getName()), project.getId());
    }
    if (edit) {
        project_input.setCurrentIndex(project_input.findData(project_id));
        project_input.setEnabled(false);
    }
    QLineEdit name_input(name, &dialog);
    name_input.setMinimumHeight(30);
    QPlainTextEdit description_input(description, &dialog);
    description_input.setMinimumHeight(80);
    QDateEdit deadline_input(&dialog);
    deadline_input.setMinimumHeight(30);
    deadline_input.setCalendarPopup(true);
    deadline_input.setDisplayFormat("yyyy-MM-dd");
    deadline_input.setDateRange(QDate(1, 1, 1), QDate(9999, 12, 31));
    QDate date = QDate::fromString(deadline, Qt::ISODate);
    bool invalid_date = edit && (!date.isValid() || date.toString(Qt::ISODate) != deadline);
    deadline_input.setDate(date.isValid() && !invalid_date ? date : QDate::currentDate());
    QComboBox status_input(&dialog);
    setupCombo(status_input);
    status_input.addItems({"To do", "In progress", "Done"});
    status_input.setCurrentText(status);
    QComboBox type_input(&dialog);
    setupCombo(type_input);
    type_input.addItem(QStringLiteral("Индивидуальная"), QStringLiteral("individual"));
    type_input.addItem(QStringLiteral("Командная"), QStringLiteral("team"));
    type_input.setCurrentIndex(type_input.findData(type));
    type_input.setEnabled(!edit);
    QListWidget members(&dialog);
    members.setMinimumHeight(120);
    members.setWordWrap(true);
    members.setSelectionMode(QAbstractItemView::NoSelection);
    // show each project member only once
    auto showMembers = [&]() {
        members.clear();
        int project = project_input.currentData().toInt();
        for (const Student& student : system.getStudents()) {
            for (const Team& team : system.getTeams()) {
                if (team.getProjectId() == project && team.hasStudent(student.getId())) {
                    QListWidgetItem* item = new QListWidgetItem(studentLabel(student), &members);
                    item->setData(Qt::UserRole, student.getId());
                    item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
                    item->setCheckState(Qt::Unchecked);
                    break;
                }
            }
        }
    };
    showMembers();
    for (int i = 0; i < members.count(); i++) {
        QListWidgetItem* item = members.item(i);
        if (std::find(student_ids.begin(), student_ids.end(), item->data(Qt::UserRole).toInt()) != student_ids.end()) {
            item->setCheckState(Qt::Checked);
        }
    }
    QObject::connect(&project_input, QOverload<int>::of(&QComboBox::currentIndexChanged), &dialog, showMembers);
    QLabel hint(QStringLiteral("Индивидуальная задача — не более одного исполнителя. Командная — любое число участников проекта."), &dialog);
    hint.setWordWrap(true);
    layout.addRow("ID", &id_input);
    layout.addRow(QStringLiteral("Проект"), &project_input);
    layout.addRow(QStringLiteral("Название"), &name_input);
    layout.addRow(QStringLiteral("Описание"), &description_input);
    layout.addRow(QStringLiteral("Срок"), &deadline_input);
    QLabel date_warning(&dialog);
    if (invalid_date) {
        date_warning.setText(QStringLiteral("Некорректный прежний срок: %1. При сохранении будет установлен выбранный срок.").arg(deadline));
        date_warning.setTextFormat(Qt::PlainText);
        date_warning.setWordWrap(true);
        layout.addRow(&date_warning);
    }
    else {
        date_warning.hide();
    }
    layout.addRow(QStringLiteral("Статус"), &status_input);
    layout.addRow(QStringLiteral("Тип"), &type_input);
    layout.addRow(QStringLiteral("Исполнители"), &members);
    layout.addRow(&hint);
    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons.button(QDialogButtonBox::Ok)->setText(QStringLiteral("Сохранить"));
    buttons.button(QDialogButtonBox::Cancel)->setText(QStringLiteral("Отмена"));
    setupFormButtons(buttons);
    layout.addRow(&buttons);
    QObject::connect(&buttons, &QDialogButtonBox::accepted, &dialog, [&]() {
        if (name_input.text().trimmed().isEmpty() || project_input.currentIndex() == -1 || type_input.currentIndex() == -1) {
            QMessageBox::warning(&dialog, QStringLiteral("Ошибка"), QStringLiteral("Выберите проект и тип, введите название задачи."));
            return;
        }
        if (!edit && system.findTask(id_input.value()) != nullptr) {
            QMessageBox::warning(&dialog, QStringLiteral("Ошибка"), QStringLiteral("Задача с таким ID уже существует."));
            return;
        }
        int count = 0;
        for (int i = 0; i < members.count(); i++) {
            if (members.item(i)->checkState() == Qt::Checked) {
                count++;
            }
        }
        if (type_input.currentData().toString() == "individual" && count > 1) {
            QMessageBox::warning(&dialog, QStringLiteral("Ошибка"), QStringLiteral("Выберите не более одного исполнителя для индивидуальной задачи."));
            return;
        }
        dialog.accept();
    });
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }
    id = id_input.value();
    project_id = project_input.currentData().toInt();
    name = name_input.text().trimmed();
    description = description_input.toPlainText();
    deadline = deadline_input.date().toString(Qt::ISODate);
    status = status_input.currentText();
    type = type_input.currentData().toString();
    student_ids.clear();
    for (int i = 0; i < members.count(); i++) {
        QListWidgetItem* item = members.item(i);
        if (item->checkState() == Qt::Checked) {
            student_ids.push_back(item->data(Qt::UserRole).toInt());
        }
    }
    return true;
}

void MainWindow::showTasks() {
    this->tasks->setRowCount(0);
    QString search = this->task_search->text().trimmed();
    for (const Task* task : this->system.getTasks()) {
        const Project* project = this->system.findProject(task->getProjectId());
        QString project_name = QString::number(task->getProjectId());
        if (project != nullptr) {
            project_name += " - " + text(project->getName());
        }
        QString type = task->getType() == "individual" ? QStringLiteral("Индивидуальная") : QStringLiteral("Командная");
        QStringList members;
        for (int student_id : task->getStudentIds()) {
            const Student* student = this->system.findStudent(student_id);
            if (student != nullptr) {
                members.append(studentLabel(*student));
            }
        }
        QStringList values = {QString::number(task->getId()), project_name, text(task->getName()), text(task->getDescription()), text(task->getDeadline()), text(task->getStatus()), type, members.join("; ")};
        if (search.isEmpty() || values.join(" ").contains(search, Qt::CaseInsensitive) || text(task->getType()).contains(search, Qt::CaseInsensitive)) {
            addRow(this->tasks, values);
        }
    }
}

int MainWindow::selectedTaskId() const {
    QList<QTableWidgetItem*> selected = this->tasks->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::information(this->tasks, QStringLiteral("Задачи"), QStringLiteral("Выберите задачу в таблице."));
        return 0;
    }
    return this->tasks->item(selected.first()->row(), 0)->text().toInt();
}

void MainWindow::addTask() {
    if (this->system.getProjects().empty()) {
        QMessageBox::information(this, QStringLiteral("Задачи"), QStringLiteral("Сначала добавьте проект."));
        return;
    }
    int id = 1;
    while (this->system.findTask(id) != nullptr && id < std::numeric_limits<int>::max()) {
        id++;
    }
    int project_id = 0;
    QString name, description;
    QString deadline = QDate::currentDate().toString(Qt::ISODate);
    QString status = "To do", type = "individual";
    std::vector<int> student_ids;
    if (!taskDialog(this, this->system, id, project_id, name, description, deadline, status, type, student_ids, false)) {
        return;
    }
    std::unique_ptr<Task> task;
    if (type == "individual") {
        task = std::make_unique<IndividualTask>(id, project_id, name.toStdString(), description.toStdString(), deadline.toStdString(), 0);
    }
    else {
        task = std::make_unique<TeamTask>(id, project_id, name.toStdString(), description.toStdString(), deadline.toStdString());
    }
    for (int student_id : student_ids) {
        task->addStudent(student_id);
    }
    if (!task->setStatus(status.toStdString()) || !this->system.addTask(std::move(task))) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"), QStringLiteral("Не удалось добавить задачу."));
        return;
    }
    this->saveChanges();
}

void MainWindow::editTask() {
    int id = this->selectedTaskId();
    const Task* task = this->system.findTask(id);
    if (task == nullptr) {
        return;
    }
    int project_id = task->getProjectId();
    QString name = text(task->getName());
    QString description = text(task->getDescription());
    QString deadline = text(task->getDeadline());
    QString status = text(task->getStatus());
    QString type = text(task->getType());
    std::vector<int> old_ids = task->getStudentIds();
    std::vector<int> student_ids = old_ids;
    if (!taskDialog(this, this->system, id, project_id, name, description, deadline, status, type, student_ids, true)) {
        return;
    }
    this->system.updateTask(id, name.toStdString(), description.toStdString(), deadline.toStdString());
    this->system.setTaskStatus(id, status.toStdString());
    for (int student_id : old_ids) {
        if (std::find(student_ids.begin(), student_ids.end(), student_id) == student_ids.end()) {
            this->system.removeTaskStudent(id, student_id);
        }
    }
    for (int student_id : student_ids) {
        this->system.addTaskStudent(id, student_id);
    }
    this->saveChanges();
}

void MainWindow::removeTask() {
    int id = this->selectedTaskId();
    if (id == 0) {
        return;
    }
    if (QMessageBox::question(this, QStringLiteral("Удаление задачи"), QStringLiteral("Удалить задачу? Проект и студенты останутся в системе."), QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes) {
        this->system.removeTask(id);
        this->saveChanges();
    }
}

void MainWindow::resultControls() {
    QWidget* page = this->results->parentWidget();
    QVBoxLayout* layout = static_cast<QVBoxLayout*>(page->layout());
    QHBoxLayout* controls = new QHBoxLayout;
    QPushButton* edit = new QPushButton(QStringLiteral("Редактировать результат"), page);
    this->result_search = new QLineEdit(page);
    this->result_search->setPlaceholderText(QStringLiteral("Поиск по проекту или результату"));
    this->result_search->setClearButtonEnabled(true);
    controls->addWidget(edit);
    controls->addWidget(this->result_search, 1);
    setupControls(controls);
    layout->insertLayout(0, controls);
    this->results->setColumnWidth(0, 95);
    this->results->setColumnWidth(1, 235);
    this->results->setColumnWidth(2, 115);
    this->results->setColumnWidth(3, 145);
    this->results->setColumnWidth(4, 145);
    this->results->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch);

    connect(edit, &QPushButton::clicked, this, &MainWindow::editResult);
    connect(this->result_search, &QLineEdit::textChanged, this, &MainWindow::showResults);
    connect(this->results, &QTableWidget::cellDoubleClicked, this, &MainWindow::editResult);
}

void MainWindow::showResults() {
    this->results->setRowCount(0);
    QString search = this->result_search->text().trimmed();
    for (const Project& project : this->system.getProjects()) {
        int id = project.getId();
        int count = this->system.getTaskCount(id);
        int done = this->system.getTaskCount(id, true);
        double progress = this->system.getProgress(id);
        QString count_text = QString("%1 / %2").arg(done).arg(count);
        QString progress_text = QString::number(progress, 'f', 1) + "%";
        QString result = text(project.getResult());
        QStringList values = {QString::number(id), text(project.getName()), text(project.getStatus()), count_text, progress_text, result};
        if (!search.isEmpty() && !values.join(" ").contains(search, Qt::CaseInsensitive)) {
            continue;
        }
        addRow(this->results, values);
        int row = this->results->rowCount() - 1;
        QProgressBar* bar = new QProgressBar(this->results);
        // scale by 10 to show decimal percentages
        bar->setRange(0, 1000);
        bar->setValue(qRound(progress * 10));
        bar->setFormat(progress_text);
        bar->setAlignment(Qt::AlignCenter);
        bar->setAttribute(Qt::WA_TransparentForMouseEvents);
        bar->setFixedHeight(24);
        QWidget* cell = new QWidget(this->results);
        cell->setAttribute(Qt::WA_TransparentForMouseEvents);
        QVBoxLayout* layout = new QVBoxLayout(cell);
        layout->setContentsMargins(6, 4, 6, 4);
        layout->addWidget(bar);
        this->results->setCellWidget(row, 4, cell);
    }
}

int MainWindow::selectedResultId() const {
    QList<QTableWidgetItem*> selected = this->results->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::information(this->results, QStringLiteral("Результаты"), QStringLiteral("Выберите проект в таблице."));
        return 0;
    }
    return this->results->item(selected.first()->row(), 0)->text().toInt();
}

void MainWindow::editResult() {
    int id = this->selectedResultId();
    const Project* project = this->system.findProject(id);
    if (project == nullptr) {
        return;
    }
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Редактирование результата"));
    dialog.resize(560, 340);
    QFormLayout layout(&dialog);
    setupForm(layout);
    QLabel name(text(project->getName()), &dialog);
    name.setTextFormat(Qt::PlainText);
    name.setWordWrap(true);
    QPlainTextEdit result(text(project->getResult()), &dialog);
    layout.addRow(QStringLiteral("Проект"), &name);
    layout.addRow(QStringLiteral("Результат"), &result);
    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons.button(QDialogButtonBox::Ok)->setText(QStringLiteral("Сохранить"));
    buttons.button(QDialogButtonBox::Cancel)->setText(QStringLiteral("Отмена"));
    setupFormButtons(buttons);
    layout.addRow(&buttons);
    connect(&buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    if (dialog.exec() == QDialog::Accepted) {
        this->system.setProjectResult(id, result.toPlainText().toStdString());
        this->saveChanges();
    }
}

void MainWindow::refresh() {
    this->showStudents();
    this->showProjects();
    this->showTeams();
    this->showTasks();
    this->showResults();
    this->statusBar()->showMessage(QStringLiteral("База данных загружена. Студентов: %1 | Проектов: %2").arg(static_cast<qulonglong>(this->system.getStudents().size())).arg(static_cast<qulonglong>(this->system.getProjects().size())));
}
