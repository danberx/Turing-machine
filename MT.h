#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLineEdit>
#include <QTableWidget>
#include <QLabel>
#include <QHeaderView>
#include <QtCore>
#include <QWidget>
#include <QPainter>
#include <QTimer>
#include <QPalette>

namespace Ui {
	class MainWindow;
}

class MainWindow : public QMainWindow
{
	Q_OBJECT

public:
	explicit MainWindow(QWidget* parent = 0);
	virtual ~MainWindow();
	bool corr_tape = false;
	bool corr_table = false;
	bool run = false;
	double speed = 1000;
	void paintEvent(QPaintEvent* event);
	char r = 'P';
	int frs = 0;

private slots:
	void end();
	void setAlphabets();
	void setTapeWord();
	void addCond();
	void delCond();
	void saveTable();
	void make_step();
	void go_run();
	void speedup();
	void speeddown();
	void pause();
	void paint_go();

private:
	QLabel* l1;
	QLabel* l2;
	QLineEdit* alphTape;
	QLineEdit* alphAdd;
	QPushButton* setAlph;
	QLineEdit* tapeWord;
	QLabel* l3;
	QPushButton* setTape;
	QTableWidget* Tape;
	QTableWidget* conds;
	QPushButton* add_cond;
	QPushButton* del_cond;
	QLabel* l4;
	QPushButton* save;
	QPushButton* m_run;
	QPushButton* m_pause;
	QPushButton* m_step;
	QLabel* l5;
	QPushButton* speed_plus;
	QPushButton* speed_minus;
	QLabel* error;
	QRect* rect;

	QTimer* timer_paint;
};

#endif // MAINWINDOW_H