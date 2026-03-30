#pragma once

#include "../include/Code.hpp"
#include <QMainWindow>
#include <qboxlayout.h>
#include <qvalidator.h>
#include <stack>

class QLineEdit;
class QTableWidget;
class QMenu;
class QAction;
class QStatusBar;
class QGroupBox;
class QLabel;
class QPushButton;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onCreateFile();
    void onOpenFile();
    void onSaveFile();
    void onSaveAsFile();
    void onExit();

    void onWrongCrypt();

    void onEncryptPolygrammic();

    void onDecryptPolygrammic();

    void onAbout();
    void onHelp();

    void onTextChanged(const QString& text);

private:
    Code* code_ = nullptr;

    void initValidator();
    void setupMenuBar();
    void setupCentralWidget(bool is_created);
    void updateMenuState();

    void showError(const QString& message);
    void showWarning(const QString& message);
    void showInfo(const QString& message);

    bool showKeyDialog(int& height, int& width);

    void initNewLine();

    std::stack<QLineEdit*> m_line_;

    QMenu* m_fileMenu_;
    QMenu* m_encryptMenu_;
    QMenu* m_decryptMenu_;
    QMenu* m_helpMenu_;

    QAction* m_createAction_;
    QAction* m_openAction_;
    QAction* m_saveAction_;
    QAction* m_saveAsAction_;
    QAction* m_exitAction_;

    QAction* m_encryptMonoalphabetAction_;
    QAction* m_encryptHomophonicAction_;
    QAction* m_encryptPolyalphabetAction_;
    QAction* m_encryptPolygrammicAction_;

    QAction* m_decryptMonoalphabetAction_;
    QAction* m_decryptHomophonicAction_;
    QAction* m_decryptPolyalphabetAction_;
    QAction* m_decryptPolygrammicAction_;

    QAction* m_aboutAction_;
    QAction* m_helpAction_;

    QVBoxLayout* mainLayout_;

    QValidator* regex_validator_;

    bool is_opened_;
    QString filename_;
};
