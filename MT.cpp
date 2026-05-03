#include "MT.h"
#include "backend.h"
#include <chrono>
#include <thread>
#include <QCoreApplication>

TuringMachine tm;

MainWindow::MainWindow(QWidget* parent)
	: QMainWindow(parent)
{
	l1 = new QLabel("Tape alphabet", this);
	l1->setGeometry(50, 0, 100, 25);
	l2 = new QLabel("Special alphabet characters", this);
	l2->setGeometry(250, 0, 200, 25);
	alphTape = new QLineEdit(this);
	alphTape->setGeometry(50, 25, 150, 25);
	alphAdd = new QLineEdit(this);
	alphAdd->setGeometry(250, 25, 150, 25);
	setAlph = new QPushButton("Set alphabets", this);
	setAlph->setGeometry(450, 25, 100, 25);
	tapeWord = new QLineEdit(this);
	tapeWord->setGeometry(50, 75, 350, 25);
	tapeWord->setEnabled(false);
	l3 = new QLabel("Tape word", this);
	l3->setGeometry(50, 50, 100, 25);
	setTape = new QPushButton("Set tape word", this);
	setTape->setGeometry(450, 75, 100, 25);
	setTape->setEnabled(false);
	Tape = new QTableWidget(this);
	Tape->setGeometry(0, 125, 600, 40);
	Tape->setColumnCount(15);
	Tape->setRowCount(2);
	for (int i = 0; i < 15; ++i) Tape->setColumnWidth(i, 39);
	Tape->setRowHeight(0, 38);
	Tape->setRowHeight(1, 0);
	Tape->horizontalHeader()->setVisible(false);
	Tape->verticalHeader()->setVisible(false);
	Tape->setEnabled(false);
	conds = new QTableWidget(this);
	conds->setGeometry(0, 185, 450, 350);
	conds->setEnabled(false);
	add_cond = new QPushButton("+", this);
	add_cond->setGeometry(110, 550, 50, 50);
	add_cond->setStyleSheet("color:green");
	add_cond->setEnabled(false);
	QFont font = add_cond->font();
	font.setPointSize(35);
	add_cond->setFont(font);
	del_cond = new QPushButton("-", this);
	del_cond->setGeometry(60, 550, 50, 50);
	del_cond->setStyleSheet("color:red");
	del_cond->setEnabled(false);
	font = del_cond->font();
	font.setPointSize(35);
	del_cond->setFont(font);
	l4 = new QLabel("Conditions", this);
	l4->setGeometry(0, 555, 60, 25);
	save = new QPushButton("SAVE", this);
	save->setGeometry(250, 550, 200, 50);
	save->setEnabled(false);
	m_run = new QPushButton("RUN", this);
	m_run->setGeometry(450, 200, 150, 50);
	m_run->setEnabled(false);
	m_pause = new QPushButton("Pause", this);
	m_pause->setEnabled(false);
	m_pause->setGeometry(450, 250, 150, 50);
	m_step = new QPushButton("Make 1 step", this);
	m_step->setGeometry(450, 300, 150, 50);
	m_step->setEnabled(false);
	l5 = new QLabel("Speed", this);
	l5->setGeometry(510, 350, 150, 25);
	speed_plus = new QPushButton("+", this);
	speed_plus->setStyleSheet("color:green");
	font = speed_plus->font();
	font.setPointSize(75);
	speed_plus->setFont(font);
	speed_plus->setGeometry(525, 375, 75, 75);
	speed_minus = new QPushButton("-", this);
	speed_minus->setStyleSheet("color:red");
	font = speed_minus->font();
	font.setPointSize(75);
	speed_minus->setFont(font);
	speed_minus->setGeometry(450, 375, 75, 75);
	speed_plus->setEnabled(false);
	speed_minus->setEnabled(false);
	error = new QLabel("ERROR: NO STOPS", this);
	error->setGeometry(450, 500, 150, 75);
	error->setStyleSheet("color:red");
	font = error->font();
	font.setPointSize(13);
	error->setFont(font);
	error->setVisible(false);

	rect = new QRect(0, 165, 40, 20);

	connect(setAlph, SIGNAL(released()), this, SLOT(setAlphabets()));
	connect(setTape, SIGNAL(released()), this, SLOT(setTapeWord()));
	connect(add_cond, SIGNAL(released()), this, SLOT(addCond()));
	connect(del_cond, SIGNAL(released()), this, SLOT(delCond()));
	connect(save, SIGNAL(released()), this, SLOT(saveTable()));
	connect(m_run, SIGNAL(released()), this, SLOT(go_run()));
	connect(speed_plus, SIGNAL(released()), this, SLOT(speedup()));
	connect(speed_minus, SIGNAL(released()), this, SLOT(speeddown()));
	connect(m_pause, SIGNAL(released()), this, SLOT(pause()));
	connect(m_step, SIGNAL(released()), this, SLOT(make_step()));

	timer_paint = new QTimer(this);
	timer_paint->setInterval(1000 / 41);
	connect(timer_paint, SIGNAL(timeout()), this, SLOT(paint_go()));
}

void MainWindow::setAlphabets() {
	tm.change_alphabets(alphTape->text().toStdString(), alphAdd->text().toStdString());
	std::vector<char> hdrs = tm.get_headers();
	conds->setColumnCount(hdrs.size() + 1);
	conds->setRowCount(tm.cnt_cond + 1);
	for (int i = 0; i <= hdrs.size(); ++i) conds->setColumnWidth(i, 50);
	conds->horizontalHeader()->setVisible(false);
	conds->verticalHeader()->setVisible(false);
	for (int i = 1; i < hdrs.size() + 1; ++i) {
		QString t = QString::fromUtf8(std::string(1, hdrs[i - 1]));
		QTableWidgetItem* p = new QTableWidgetItem(t);
		QFont font = p->font();
		font.setPointSize(12);
		p->setFont(font);
		p->setTextAlignment(Qt::AlignHCenter);
		p->setFlags(Qt::ItemIsEditable);
		conds->setItem(0, i, p);
	}
	for (int i = 1; i <= tm.cnt_cond; ++i) {
		QString t = QString::fromUtf8("q" + std::to_string(i - 1));
		QTableWidgetItem* p = new QTableWidgetItem(t);
		QFont font = p->font();
		font.setPointSize(12);
		p->setFont(font);
		p->setTextAlignment(Qt::AlignHCenter);
		p->setFlags(Qt::ItemIsEditable);
		conds->setItem(i, 0, p);
	}
	std::map<char, std::vector<std::string>> m = tm.get_cond();
	for (int i = 1; i <= tm.cnt_cond; ++i) {
		for (int j = 1; j <= hdrs.size(); ++j) {
			QString t = QString::fromUtf8(m[hdrs[j - 1]][i - 1]);
			QTableWidgetItem* p = new QTableWidgetItem(t);
			conds->setItem(i, j, p);
		}
	}
	setTapeWord();
	tapeWord->setEnabled(true);
	setTape->setEnabled(true);
	conds->setEnabled(true);
	add_cond->setEnabled(true);
	del_cond->setEnabled(true);
	save->setEnabled(true);
}

void MainWindow::setTapeWord() {
	if (tm.set_tape(tapeWord->text().toStdString())) {
		corr_tape = true;
		tapeWord->setStyleSheet("QLineEdit"
			"{"
			"background : Black;"
			"}");
		std::string s = tapeWord->text().toStdString();
		int i;
		for (i = 0; i < 15; ++i) {
			if (i >= s.size()) {
				break;
			}
			QString t = QString::fromUtf8(s.substr(i, 1));
			QTableWidgetItem* p = new QTableWidgetItem(t);
			QFont font = p->font();
			font.setPointSize(20);
			font.setBold(true);

			p->setFont(font);
			p->setTextAlignment(Qt::AlignHCenter);
			//p->setBackground(Qt::gray);
			Tape->setItem(0, i, p);
		}
		for (i; i < 15; ++i) {
			QTableWidgetItem* p = new QTableWidgetItem(' ');
			QFont font = p->font();
			font.setPointSize(20);
			p->setFont(font);
			p->setTextAlignment(Qt::AlignHCenter);
			//p->setBackground(Qt::gray);
			Tape->setItem(0, i, p);
		}
		if (corr_table) {
			m_run->setEnabled(true);
		}
	}
	else {
		m_run->setEnabled(false);
		corr_tape = false;
		tapeWord->setStyleSheet("QLineEdit"
			"{"
			"background : Red;"
			"}");
		for (int i = 0; i < 15; ++i) {
			QTableWidgetItem* p = new QTableWidgetItem(' ');
			QFont font = p->font();
			font.setPointSize(20);
			p->setFont(font);
			p->setTextAlignment(Qt::AlignHCenter);
			Tape->setItem(0, i, p);
		}
	}
}

void MainWindow::addCond() {
	tm.add_condition();
	conds->setRowCount(tm.cnt_cond + 1);
	QString t = QString::fromUtf8("q" + std::to_string(tm.cnt_cond - 1));
	QTableWidgetItem* p = new QTableWidgetItem(t);
	QFont font = p->font();
	font.setPointSize(12);
	p->setFont(font);
	p->setTextAlignment(Qt::AlignHCenter);
	p->setFlags(Qt::ItemIsEditable);
	conds->setItem(tm.cnt_cond, 0, p);
	for (int i = 1; i <= tm.get_headers().size(); ++i) {
		p = new QTableWidgetItem("");
		conds->setItem(tm.cnt_cond, i, p);
	}
}

void MainWindow::delCond() {
	tm.delete_condition();
	conds->setRowCount(tm.cnt_cond + 1);
}

void MainWindow::saveTable() {
	std::vector<char> hdrs = tm.get_headers();
	std::vector<std::vector<std::string>> arr(tm.cnt_cond, std::vector<std::string>(hdrs.size()));
	for (int i = 1; i <= tm.cnt_cond; ++i) {
		for (int j = 1; j <= hdrs.size(); ++j) {
			QTableWidgetItem* it = conds->item(i, j);
			arr[i - 1][j - 1] = it->text().toStdString();
		}
	}
	tm.save(arr);
	if (tm.check()) {
		m_run->setEnabled(true);
		corr_table = 1;
		error->setVisible(false);
		for (int i = 1; i <= tm.cnt_cond; ++i) {
			for (int j = 0; j <= hdrs.size(); ++j) {
				QTableWidgetItem* it = conds->item(i, j);
				//it->setBackground(Qt::white);
			}
		}
	}
	else {
		m_run->setEnabled(false);
		if (tm.error.first == -2) {
			error->setVisible(true);
			for (int i = 1; i <= tm.cnt_cond; ++i) {
				for (int j = 1; j <= hdrs.size(); ++j) {
					QTableWidgetItem* it = conds->item(i, j);
					//it->setBackground(Qt::white);
				}
			}
		}
		else {
			error->setVisible(false);
			for (int i = 1; i <= tm.cnt_cond; ++i) {
				for (int j = 1; j <= hdrs.size(); ++j) {
					QTableWidgetItem* it = conds->item(i, j);
					if (i == tm.error.first + 1 && j == tm.error.second + 1) {
						it->setBackground(Qt::red);
					}
					else {
						//it->setBackground(Qt::white);
					}
				}
			}
		}
	}
}

void MainWindow::make_step() {
	std::vector<char> arr = tm.return_tape();
	r = tm.go;
	if (m_pause->text() == "Play") {
		if (tm.run) {
			r = 'P';
			paint_go();
		}

	}
	for (int i = 0; i < 15; ++i) {
		QTableWidgetItem* it = Tape->item(0, i);
		it->setText(QString::fromUtf8(std::string(1, arr[i])));
		if (i == tm.cur_on_tape) {
			it->setBackground(Qt::green);

		}
		else {
			it->setBackground(Qt::gray);
		}
		Tape->setItem(0, i, it);
	}
	for (int i = 1; i <= tm.cnt_cond; ++i) {
		for (int j = 0; j <= tm.get_headers().size(); ++j) {
			QTableWidgetItem* it = conds->item(i, j);
			//it->setBackground(Qt::white);
		}
	}
	for (int i = 0; i <= tm.get_headers().size(); ++i) {
		QTableWidgetItem* it = conds->item(tm.get_curcond() + 1, i);
		//it->setBackground(Qt::green);
	}
	if (tm.run) {
		tm.make_step();
	}
	else {
		timer_paint->stop();
		go_run();
	}
}

void MainWindow::go_run() {
	if (m_run->text() == "RUN") {
		timer_paint->setInterval(1000 / 41);
		timer_paint->start();
		rect->setTopLeft(QPoint(0, 165));
		rect->setBottomRight(QPoint(40, 185));
		repaint();
		m_run->setText("BREAK");
		speed_plus->setEnabled(true);
		speed_minus->setEnabled(true);
		tm.break_to_begin();
		tm.run = true;
		frs = 0;
		alphTape->setEnabled(false);
		alphAdd->setEnabled(false);
		setAlph->setEnabled(false);
		tapeWord->setEnabled(false);
		setTape->setEnabled(false);
		conds->setEnabled(false);
		add_cond->setEnabled(false);
		del_cond->setEnabled(false);
		save->setEnabled(false);
		m_pause->setEnabled(true);
		speed = 1000;
	}
	else {
		m_run->setText("RUN");
		speed_plus->setEnabled(false);
		speed_minus->setEnabled(false);
		tm.break_to_begin();
		tm.run = false;
		frs = 0;

		m_pause->setEnabled(false);
		alphTape->setEnabled(true);
		alphAdd->setEnabled(true);
		setAlph->setEnabled(true);
		tapeWord->setEnabled(true);
		setTape->setEnabled(true);
		conds->setEnabled(true);
		add_cond->setEnabled(true);
		del_cond->setEnabled(true);
		save->setEnabled(true);
		m_step->setEnabled(false);
		m_pause->setText("Pause");
		rect->setTopLeft(QPoint(0, 165));
		rect->setBottomRight(QPoint(40, 185));
		repaint();
		timer_paint->stop();
		speed = 1000;
	}
}

void MainWindow::speedup() {
	if (speed < 200) {
		return;
	}
	speed /= 2;
	timer_paint->setInterval(speed / 41);
}

void MainWindow::speeddown() {
	if (speed > 1900) {
		return;
	}
	speed *= 2;
	timer_paint->setInterval(speed / 41);
}

void MainWindow::pause() {
	if (m_pause->text() == "Pause") {
		m_pause->setText("Play");
		m_step->setEnabled(true);
		rect->setTopLeft(QPoint(tm.cur_on_tape * 40 - tm.cur_on_tape, 165));
		rect->setBottomRight(QPoint(tm.cur_on_tape * 40 - tm.cur_on_tape + 40, 185));
		repaint();
		timer_paint->stop();
	}
	else {
		m_pause->setText("Pause");
		m_step->setEnabled(false);
		timer_paint->start();
	}
}

void MainWindow::paint_go() {
	if (rect->left() == (tm.cur_on_tape) * 40) {
		make_step();
	}
	if (r == 'P') {
		rect->setTopLeft(QPoint(tm.cur_on_tape * 40, 165));
		rect->setBottomRight(QPoint(tm.cur_on_tape * 40 + 40, 185));
		repaint();
		return;
	}
	if (r == 'L') {
		int x = rect->left();
		rect->setTopLeft(QPoint(x - 1, 165));
		rect->setBottomRight(QPoint(x + 40, 185));
		repaint();
		return;
	}
	if (r == 'R') {
		int x = rect->left();
		rect->setTopLeft(QPoint(x + 1, 165));
		rect->setBottomRight(QPoint(x + 41, 185));
		repaint();
		return;
	}
}

void MainWindow::paintEvent(QPaintEvent* event) {
	QPainter painter(this);
	painter.setBrush(QBrush(QColor(0, 255, 0, 100), Qt::SolidPattern));
	
	painter.drawRect(*rect);
}

void MainWindow::end() {
}

MainWindow::~MainWindow()
{

}