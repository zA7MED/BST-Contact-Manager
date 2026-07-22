#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>
#include <QFileDialog>
#include <QDialog>
#include <QInputDialog>

#include "BST.h"

using ContactBST = BST<std::string, std::string>;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addButton_clicked();
    void on_removeButton_clicked();
    void on_searchButton_clicked();
    void on_printButton_clicked();
    void on_clearAllButton_clicked();
    void on_importButton_clicked();
    void on_exportButton_clicked();
    void on_editButton_clicked();

    void refreshContactList();

private:
    ContactBST contactList;

    QLineEdit *nameLineEdit;
    QLineEdit *numberLineEdit;
    QListWidget *contactListWidget;
    QPushButton *addButton;
    QPushButton *removeButton;
    QPushButton *searchButton;
    QPushButton *printButton;
    QPushButton *clearAllButton;
    QPushButton *importButton;
    QPushButton *exportButton;
    QPushButton *editButton;

    void setupUI();
};

#endif
