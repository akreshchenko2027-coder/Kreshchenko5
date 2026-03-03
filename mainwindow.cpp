#include "mainwindow.h"

#include <QPlainTextEdit>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QClipboard>
#include <QApplication>
#include <QMimeData>
#include <QCloseEvent>
#include <QSignalBlocker>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), modified(false)
{
    resize(900, 600);

    editor = new QPlainTextEdit(this);
    setCentralWidget(editor);

    createActions();
    createMenus();
    createToolBar();
    createStatusBar();

    connect(editor, &QPlainTextEdit::textChanged,
            this, &MainWindow::onTextChanged);

    connect(editor, &QPlainTextEdit::copyAvailable,
            actionCopy, &QAction::setEnabled);
    connect(editor, &QPlainTextEdit::copyAvailable,
            actionCut, &QAction::setEnabled);

    connect(QApplication::clipboard(), &QClipboard::dataChanged,
            this, &MainWindow::updateActions);

    updateWindowTitle();
    updateActions();
}

MainWindow::~MainWindow() {}


// ================= ACTIONS =================

void MainWindow::createActions()
{
    actionNew = new QAction("New", this);
    connect(actionNew, &QAction::triggered, this, &MainWindow::newFile);

    actionOpen = new QAction("Open", this);
    connect(actionOpen, &QAction::triggered, this, &MainWindow::openFile);

    actionSave = new QAction("Save", this);
    connect(actionSave, &QAction::triggered, this, &MainWindow::saveFile);

    actionSaveAs = new QAction("Save As", this);
    connect(actionSaveAs, &QAction::triggered, this, &MainWindow::saveFileAs);

    actionExit = new QAction("Exit", this);
    connect(actionExit, &QAction::triggered, this, &QWidget::close);

    actionCut = new QAction("Cut", this);
    connect(actionCut, &QAction::triggered, editor, &QPlainTextEdit::cut);

    actionCopy = new QAction("Copy", this);
    connect(actionCopy, &QAction::triggered, editor, &QPlainTextEdit::copy);

    actionPaste = new QAction("Paste", this);
    connect(actionPaste, &QAction::triggered, editor, &QPlainTextEdit::paste);

    actionSelectAll = new QAction("Select All", this);
    connect(actionSelectAll, &QAction::triggered, editor, &QPlainTextEdit::selectAll);

    actionAbout = new QAction("About", this);
    connect(actionAbout, &QAction::triggered, [this]{
        QMessageBox::about(this, "About",
                           "Kreshchenko5\nQt Text Editor");
    });
}


// ================= MENUS =================

void MainWindow::createMenus()
{
    auto fileMenu = menuBar()->addMenu("File");
    fileMenu->addAction(actionNew);
    fileMenu->addAction(actionOpen);
    fileMenu->addAction(actionSave);
    fileMenu->addAction(actionSaveAs);
    fileMenu->addSeparator();
    fileMenu->addAction(actionExit);

    auto editMenu = menuBar()->addMenu("Edit");
    editMenu->addAction(actionCut);
    editMenu->addAction(actionCopy);
    editMenu->addAction(actionPaste);
    editMenu->addAction(actionSelectAll);

    auto helpMenu = menuBar()->addMenu("Help");
    helpMenu->addAction(actionAbout);
}


// ================= TOOLBAR =================

void MainWindow::createToolBar()
{
    auto tb = addToolBar("Main");
    tb->addAction(actionNew);
    tb->addAction(actionOpen);
    tb->addAction(actionSave);
}


// ================= STATUS BAR =================

void MainWindow::createStatusBar()
{
    statusBar()->showMessage("Ready");
}


// ================= FILE LOGIC =================

void MainWindow::newFile()
{
    editor->clear();
    currentFile.clear();
    modified = false;
    updateWindowTitle();
}

void MainWindow::openFile()
{
    QString path = QFileDialog::getOpenFileName(this);
    if (path.isEmpty())
        return;

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    editor->setPlainText(in.readAll());

    currentFile = path;
    modified = false;
    updateWindowTitle();
}

bool MainWindow::saveFile()
{
    if (currentFile.isEmpty())
        return saveFileAs();

    return saveToPath(currentFile);
}

bool MainWindow::saveFileAs()
{
    QString path = QFileDialog::getSaveFileName(this);
    if (path.isEmpty())
        return false;

    return saveToPath(path);
}

bool MainWindow::saveToPath(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream out(&file);
    out << editor->toPlainText();

    currentFile = path;
    modified = false;
    updateWindowTitle();
    return true;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    event->accept();
}


// ================= UI UPDATE =================

void MainWindow::onTextChanged()
{
    modified = true;
    updateWindowTitle();
}

void MainWindow::updateWindowTitle()
{
    QString name = currentFile.isEmpty() ? "Untitled" : currentFile;
    if (modified)
        name += " *";

    setWindowTitle(name + " - Kreshchenko5");
}

void MainWindow::updateActions()
{
    const QMimeData* mime = QApplication::clipboard()->mimeData();
    actionPaste->setEnabled(mime && mime->hasText());
}
