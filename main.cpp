#include "MT.h"
#include <QApplication>

int main(int argc, char* argv[]) {
	QApplication app(argc, argv);
	MainWindow mainWindow;
	mainWindow.setGeometry(350, 150, 600, 600);
	mainWindow.show();
	return app.exec();
}