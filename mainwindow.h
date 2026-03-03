#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QPlainTextEdit;
class QAction;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    QPlainTextEdit *editor;

    QString currentFile;
    bool modified = false;

    QAction *actionNew;
    QAction *actionOpen;
    QAction *actionSave;
    QAction *actionSaveAs;
    QAction *actionExit;
    QAction *actionCut;
    QAction *actionCopy;
    QAction *actionPaste;
    QAction *actionSelectAll;
    QAction *actionAbout;

    void createActions();
    void createMenus();
    void createToolBar();
    void createStatusBar();

    void newFile();
    void openFile();
    bool saveFile();
    bool saveFileAs();
    bool saveToPath(const QString &path);

    bool maybeSave();
    void updateWindowTitle();
    void updateActions();

private slots:
    void onTextChanged();
};

#endif
