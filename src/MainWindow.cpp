#include "MainWindow.h"
#include <QDebug>
#include <QInputDialog>
#include <QHBoxLayout>
#include <sstream>
#include <QCoreApplication>
#include <QFile>
#include <QFormLayout>
#include <QIntValidator>
#include <QDir>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    QString appPath = QCoreApplication::applicationDirPath();
    QString filePath = appPath + "/contacts.txt";
    contactList.setFilePath(filePath.toStdString());

    setupUI();

    contactList.loadFile();
    refreshContactList();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    this->resize(800, 600);

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    nameLineEdit = new QLineEdit(this);
    nameLineEdit->setPlaceholderText("Enter full name");
    numberLineEdit = new QLineEdit(this);
    numberLineEdit->setPlaceholderText("Enter number");

    addButton = new QPushButton("Add Contact", this);
    editButton = new QPushButton("Edit Contact", this);
    removeButton = new QPushButton("Remove Contact", this);
    searchButton = new QPushButton("Search Contact", this);
    printButton = new QPushButton("Refresh/Print All", this);
    clearAllButton = new QPushButton("Clear All Contacts", this);
    importButton = new QPushButton("Import (Load File)", this);
    exportButton = new QPushButton("Export (Save As)", this);
    contactListWidget = new QListWidget(this);
    contactListWidget->setMinimumHeight(300);


    QHBoxLayout *inputLayout = new QHBoxLayout();
    inputLayout->addWidget(new QLabel("Name:", this));
    inputLayout->addWidget(nameLineEdit);
    inputLayout->addWidget(new QLabel("Number:", this));
    inputLayout->addWidget(numberLineEdit);


    QHBoxLayout *actionLayout = new QHBoxLayout();
    actionLayout->addWidget(addButton);
    actionLayout->addWidget(editButton);
    actionLayout->addWidget(removeButton);
    actionLayout->addWidget(searchButton);

    QHBoxLayout *utilityLayout = new QHBoxLayout();
    utilityLayout->addWidget(printButton);
    utilityLayout->addWidget(importButton);
    utilityLayout->addWidget(exportButton);
    utilityLayout->addWidget(clearAllButton);


    mainLayout->addLayout(inputLayout);
    mainLayout->addLayout(actionLayout);
    mainLayout->addLayout(utilityLayout);
    mainLayout->addWidget(contactListWidget);

    setCentralWidget(centralWidget);
    setWindowTitle("Qt BST Contact Manager - Simplified");
    connect(addButton, &QPushButton::clicked, this, &MainWindow::on_addButton_clicked);
    connect(editButton, &QPushButton::clicked, this, &MainWindow::on_editButton_clicked);
    connect(removeButton, &QPushButton::clicked, this, &MainWindow::on_removeButton_clicked);
    connect(searchButton, &QPushButton::clicked, this, &MainWindow::on_searchButton_clicked);
    connect(printButton, &QPushButton::clicked, this, &MainWindow::on_printButton_clicked);
    connect(clearAllButton, &QPushButton::clicked, this, &MainWindow::on_clearAllButton_clicked);

    connect(importButton, &QPushButton::clicked, this, &MainWindow::on_importButton_clicked);
    connect(exportButton, &QPushButton::clicked, this, &MainWindow::on_exportButton_clicked);

    connect(nameLineEdit, &QLineEdit::returnPressed, this, [=]() {
        numberLineEdit->setFocus();
    });
}


void MainWindow::refreshContactList()
{
    std::stringstream ss;
    std::streambuf* oldCout = std::cout.rdbuf(ss.rdbuf());

    contactList.print();

    std::cout.rdbuf(oldCout);

    contactListWidget->clear();
    QString output = QString::fromStdString(ss.str());

    for (const QString& line : output.split('\n', Qt::SkipEmptyParts)) {
        contactListWidget->addItem(line.trimmed());
    }
}

void MainWindow::on_addButton_clicked()
{
    std::string name = nameLineEdit->text().toStdString();
    std::string number = numberLineEdit->text().toStdString();

    if (name.empty() || number.empty()) {
        QMessageBox::warning(this, "Input Error", "Name and Number cannot be empty.");
        return;
    }

    bool added = contactList.insert(name, number);

    if (added) {
        refreshContactList();
    } else {
        QMessageBox::warning(this, "Error", "Number already exists!");
    }

    nameLineEdit->clear();
    numberLineEdit->clear();
}

void MainWindow::on_removeButton_clicked()
{
    bool ok;
    QString input = QInputDialog::getText(this,
                                          "Remove Contact",
                                          "Enter Name or Number to remove:",
                                          QLineEdit::Normal,
                                          QString(),
                                          &ok);

    if (ok && !input.isEmpty()) {
        std::string key = input.toStdString();

        bool isNumber = input.trimmed().toLongLong(&ok) && ok;

        if (isNumber) {
            contactList.remove(key);
        } else {
            contactList.removeByName(key);
        }

        QMessageBox::information(this, "Action Complete", "Removal attempt finished. Check list for result.");
        refreshContactList();
    }
}

void MainWindow::on_searchButton_clicked()
{
    bool ok;
    QString input = QInputDialog::getText(this,
                                          "Search Contact",
                                          "Enter Name or Number to search:",
                                          QLineEdit::Normal,
                                          QString(),
                                          &ok);

    if (ok && !input.isEmpty()) {
        std::string key = input.toStdString();
        ContactBST::Node* result = nullptr;

        bool isNumber = input.trimmed().toLongLong(&ok) && ok;

        if (isNumber) {
            result = contactList.searchByNumberPublic(key);
        } else {
            result = contactList.searchByNamePublic(key);
        }

        if (result) {
            QString message = QString("Found: %1 - %2").arg(
                QString::fromStdString(result->name),
                QString::fromStdString(result->number)
                );
            QMessageBox::information(this, "Search Result", message);
        } else {
            QMessageBox::information(this, "Search Result", "Contact not found.");
        }
    }
}

void MainWindow::on_editButton_clicked()
{
    bool ok;
    QString searchKey = QInputDialog::getText(this,
                                              "Edit Contact",
                                              "Enter Name or Number of the contact you want to EDIT:",
                                              QLineEdit::Normal,
                                              QString(),
                                              &ok);

    if (!ok || searchKey.isEmpty()) return;

    std::string key = searchKey.toStdString();
    ContactBST::Node* target = nullptr;
    bool isNumberSearch = searchKey.trimmed().toLongLong(&ok) && ok;

    if (isNumberSearch) {
        target = contactList.searchByNumberPublic(key);
    } else {
        target = contactList.searchByNamePublic(key);
    }

    if (!target) {
        QMessageBox::warning(this, "Not Found", "Contact not found with that Name or Number.");
        return;
    }

    QDialog editDialog(this);
    editDialog.setWindowTitle("Edit Contact Details");

    QFormLayout form(nullptr);

    QLineEdit newNameEdit;
    newNameEdit.setText(QString::fromStdString(target->name));
    form.addRow("New Name:", &newNameEdit);

    QLineEdit newNumberEdit;
    newNumberEdit.setText(QString::fromStdString(target->number));
    newNumberEdit.setValidator(new QIntValidator(0, 999999999, &newNumberEdit));
    form.addRow("New Number:", &newNumberEdit);

    QPushButton saveButton("Save Changes");
    QPushButton cancelButton("Cancel");

    QHBoxLayout buttonLayout;
    buttonLayout.addWidget(&saveButton);
    buttonLayout.addWidget(&cancelButton);
    form.addRow(&buttonLayout);

    connect(&saveButton, &QPushButton::clicked, &editDialog, &QDialog::accept);
    connect(&cancelButton, &QPushButton::clicked, &editDialog, &QDialog::reject);

    editDialog.setLayout(&form);

    if (editDialog.exec() == QDialog::Accepted) {
        std::string newName = newNameEdit.text().toStdString();
        std::string newNumber = newNumberEdit.text().toStdString();

        if (newName.empty() || newNumber.empty()) {
            QMessageBox::warning(this, "Error", "Name and Number cannot be empty.");
            return;
        }

        bool success = contactList.editByNumber(target->number, newName, newNumber);

        if (success) {
            QMessageBox::information(this, "Success", "Contact updated successfully!");
            refreshContactList();
        } else {
            QMessageBox::critical(this, "Error", "Failed to update contact.");
        }
    }
}

void MainWindow::on_printButton_clicked()
{
    refreshContactList();
}

void MainWindow::on_clearAllButton_clicked()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirm Clear",
                                  "Are you sure you want to delete ALL contacts? This is irreversible.",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        contactList.clearAll();
        refreshContactList();
        QMessageBox::information(this, "Success", "All contacts cleared!");
    }
}


void MainWindow::on_importButton_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Import Contacts File"),
                                                    QDir::homePath(),
                                                    tr("Contact Files (*.txt);;All Files (*.*)"));

    if (!fileName.isEmpty()) {
        if (!QFile::exists(fileName)) {
            QMessageBox::critical(this, "Import Error", "Selected file does not exist.");
            return;
        }

        contactList.clearAll();
        contactList.setFilePath(fileName.toStdString());
        contactList.loadFile();
        refreshContactList();

        QMessageBox::information(this, "Import Successful", QString("Contacts loaded from:\n%1").arg(fileName));
    }
}

void MainWindow::on_exportButton_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this,
                                                    tr("Export Contacts File"),
                                                    QDir::homePath() + "/contacts_export.txt",
                                                    tr("Contact Files (*.txt)"));

    if (!fileName.isEmpty()) {
        contactList.setFilePath(fileName.toStdString());
        contactList.saveFile();

        QMessageBox::information(this, "Export Successful", QString("Contacts saved to:\n%1").arg(fileName));
    }
}
