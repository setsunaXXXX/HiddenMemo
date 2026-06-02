#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

// 1. デザイン画面（.uiファイル）と連携するための準備
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

// 2. メイン画面の「設計図」本体
class MainWindow : public QMainWindow
{
    Q_OBJECT // 🌟 Qtの魔法の言葉（ボタンのクリックなどを検知するために必須）

public:
    // 画面が作られるとき（誕生）と、閉じられるとき（消滅）の処理
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    // 🌟 アプリのメイン機能たち（ユーザーが操作したときに動く「受け皿」）
    void on_action_3_triggered();         // 「名前を付けて保存」の処理
    void slotNewTab();                    // 追加：新しいタブを作る処理
    void slotNewWindow();                 // 追加：新しいウィンドウを開く処理
    void toggleVisibility();              // 追加：伏字（マルバツ）を切り替える処理
    void onTabChanged(int index);         // 追加：タブが切り替わったときの安全処理
    void slotSave();                      // 追加：上書き保存する処理
    void slotOpen();                      // 追加：ファイルを開く処理

private:
    // デザイン画面（.ui）で作ったボタンやテキストボックスなどを操作するためのリモコン
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H