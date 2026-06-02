#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QPlainTextEdit> // ←これを追加しました
#include <QPushButton>    // ←これを追加した

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 🌟【魔法その1】タブをウィンドウ全体に限界まで広げる（これだけで超広くなります！）
    setCentralWidget(ui->tabWidget);

    // 🌟【魔法その2】メニューバーをタブの左側の隙間にすっぽり引っ越しさせる！
    // これでメニューの行が消滅して、タブと同じ高さ（1行）にまとまります。
    ui->tabWidget->setCornerWidget(ui->menubar, Qt::TopLeftCorner);

    // 【配置の自動修正】ズレていたエディタを強制的にタブのなかに綺麗に収めます
    ui->tabWidget->clear();
    ui->tabWidget->addTab(ui->plainTextEdit_2, tr("メイン"));

    // ①「名前を付けて保存」に Ctrl+shift+S を割り当て
    ui->action_3->setShortcut(QKeySequence(tr("Ctrl+shift+S")));
    ui->action_3->setText(tr("名前を付けて保存")); // メニューの表示名も念のため上書き

    // 🌟【新規】「開く」アクションを作成して Ctrl+O を割り当て！
    QAction *openAction = new QAction(tr("開く"), this);
    openAction->setShortcut(QKeySequence(tr("Ctrl+O")));
    connect(openAction, &QAction::triggered, this, &MainWindow::slotOpen);

    // 🌟【新規】「保存（上書き）」アクションを作成して Ctrl+S を割り当て！
    QAction *saveAction = new QAction(tr("保存"), this);
    saveAction->setShortcut(QKeySequence(tr("Ctrl+S")));
    connect(saveAction, &QAction::triggered, this, &MainWindow::slotSave);

    // メモ帳と同じように「名前を付けて保存」の上に「保存」を配置する
    ui->menu->insertAction(ui->action_3, saveAction);
    ui->menu->insertAction(saveAction, openAction); // ★保存アクションの上に挿入！

    // ②「新しいタブ」の機能を追加（Ctrl+T で動きます）
    QAction *newTabAction = new QAction(tr("新しいタブ"), this);
    newTabAction->setShortcut(QKeySequence(tr("Ctrl+T")));
    connect(newTabAction, &QAction::triggered, this, &MainWindow::slotNewTab);
    ui->menu->addAction(newTabAction);

    // ③「新しいウィンドウ」の機能を追加（Ctrl+N で動きます）
    QAction *newWinAction = new QAction(tr("新しいウィンドウ"), this);
    newWinAction->setShortcut(QKeySequence(tr("Ctrl+N")));
    connect(newWinAction, &QAction::triggered, this, &MainWindow::slotNewWindow);
    ui->menu->addAction(newWinAction);

    // 🌟【新機能】文字の表示・非表示を切り替えるボタンを「右上」に配置
    QPushButton *toggleBtn = new QPushButton("×", this); // 初期状態は×（隠しモード）
    toggleBtn->setFixedWidth(40); // 押しやすいようにちょっと幅を固定
    toggleBtn->setStyleSheet("font-weight: bold; background-color: #f0f0f0;");
    connect(toggleBtn, &QPushButton::clicked, this, &MainWindow::toggleVisibility);
    ui->tabWidget->setCornerWidget(toggleBtn, Qt::TopRightCorner); // 右上の隙間にポイッ

    // 🌟【安全機能】タブが切り替わったら自動で「×（隠し）」に戻す設定
    connect(ui->tabWidget, &QTabWidget::currentChanged, this, &MainWindow::onTabChanged);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// 保存（メニューをクリックするか、Ctrl+S を押すと動きます）
void MainWindow::on_action_3_triggered()
{
    QString fileName = QFileDialog::getSaveFileName(this,
                                                    tr("パスワードを保存"), "C:/Project/password.txt", tr("テキストファイル (*.txt)"));

    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);

        // いま開いているタブのテキストエディタの中身を自動で判別して保存します
        QWidget *currentWidget = ui->tabWidget->currentWidget();
        QPlainTextEdit *currentEditor = qobject_cast<QPlainTextEdit*>(currentWidget);

        if (currentEditor) {
            out << currentEditor->toPlainText();
        }
        file.close();
    }
}

// 新しいタブを作る処理（Ctrl+T が押されたとき）
void MainWindow::slotNewTab()
{
    QPlainTextEdit *newEditor = new QPlainTextEdit(this);

    // 新しく作ったタブの入力欄も、自動で「文字を透明」にします
    newEditor->setStyleSheet("QPlainTextEdit { color: transparent; } QMenu { color: black; }");

    // タブを追加して、自動的にそのタブに画面を切り替えます
    int index = ui->tabWidget->addTab(newEditor, tr("新しいタブ"));
    ui->tabWidget->setCurrentIndex(index);
}

// 新しいウィンドウを開く処理（Ctrl+N が押されたとき）
void MainWindow::slotNewWindow()
{
    MainWindow *newWindow = new MainWindow();
    newWindow->setAttribute(Qt::WA_DeleteOnClose); // ウィンドウを閉じたらメモリを自動解放する安全設定
    newWindow->show();
}

// ボタンがクリックされたときに、○（表示）と×（非表示）を切り替える
void MainWindow::toggleVisibility()
{
    // 右上のコーナーに置いたボタンを捕まえる
    QPushButton *btn = qobject_cast<QPushButton*>(ui->tabWidget->cornerWidget(Qt::TopRightCorner));
    if (!btn) return;

    // いま開いているタブのエディタを捕まえる
    QWidget *currentWidget = ui->tabWidget->currentWidget();
    QPlainTextEdit *currentEditor = qobject_cast<QPlainTextEdit*>(currentWidget);
    if (!currentEditor) return;

    if (btn->text() == "×") {
        // 【オン】文字を見えるようにして、ボタンを「○」にする
        currentEditor->setStyleSheet("");
        btn->setText("○");
        btn->setStyleSheet("font-weight: bold; background-color: #aaffaa;"); // オン時は緑っぽくして分かりやすく
    } else {
        // 【オフ】文字を透明にして隠し、ボタンを「×」にする
        currentEditor->setStyleSheet("QPlainTextEdit { color: transparent; } QMenu { color: black; }");
        btn->setText("×");
        btn->setStyleSheet("font-weight: bold; background-color: #f0f0f0;"); // オフ時は元の色に
    }
}

// 別のタブに切り替えたら、安全のために自動で「×（非表示）」モードにリセットする
void MainWindow::onTabChanged(int index)
{
    Q_UNUSED(index);
    QPushButton *btn = qobject_cast<QPushButton*>(ui->tabWidget->cornerWidget(Qt::TopRightCorner));
    if (btn) {
        btn->setText("×");
        btn->setStyleSheet("font-weight: bold; background-color: #f0f0f0;");
    }

    QWidget *currentWidget = ui->tabWidget->currentWidget();
    QPlainTextEdit *currentEditor = qobject_cast<QPlainTextEdit*>(currentWidget);
    if (currentEditor) {
        currentEditor->setStyleSheet("QPlainTextEdit { color: transparent; } QMenu { color: black; }");
    }
}

// 🌟 ↓↓↓ 一番下に追加 ↓↓↓

// 「保存（Ctrl+S）」が押されたときの処理
void MainWindow::slotSave()
{
    // 💡 本来の「上書き保存」は、「今開いているファイルのパス」を記憶しておき、
    // そこに直接上書きする処理を書きます。

    // ただ、まだ一度も保存していない（新規作成したばかり）の場合は、
    // 本家のメモ帳と同じように「名前を付けて保存」の画面を出してあげるのが親切です。

    // 今回はとりあえず枠組みとして、「名前を付けて保存（action_3）」を呼び出すようにしておきます。
    // （後で上書き保存の仕組みを作るときに、ここを書き換えます！）
    on_action_3_triggered();
}

// 🌟 ↓↓↓ 一番下に追加 ↓↓↓

// 「開く（Ctrl+O）」が押されたときの処理
void MainWindow::slotOpen()
{
    // ファイル選択のダイアログを出す
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("ファイルを開く"), "C:/Project", tr("テキストファイル (*.txt);;すべてのファイル (*.*)"));

    // キャンセルされたら何もしないで戻る
    if (fileName.isEmpty()) return;

    // ファイルを読み込みモードで開く
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }

    // 中身を全部読み込む
    QTextStream in(&file);
    QString content = in.readAll();
    file.close();

    // 今開いているタブのエディタを捕まえて、読み込んだテキストをセットする
    QWidget *currentWidget = ui->tabWidget->currentWidget();
    QPlainTextEdit *currentEditor = qobject_cast<QPlainTextEdit*>(currentWidget);

    if (currentEditor) {
        currentEditor->setPlainText(content);

        // 🌟【おまけ】タブの名前を「読み込んだファイルの名前」に変更する！
        QFileInfo fileInfo(fileName);
        ui->tabWidget->setTabText(ui->tabWidget->currentIndex(), fileInfo.fileName());
    }
}