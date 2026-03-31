#include <QtWidgets/QApplication>
#include "MainWindow.h"
#include "ShareHeader.h"

#include <QDir>
#include <QFile>
#include <QTextStream>

void loadFileToText(QString strSourcePath, QString strDestFile)
{
	QDir dir(strSourcePath);
	QFileInfoList listInfo = dir.entryInfoList(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot);

	QFile fileDest(strDestFile);
	if (!fileDest.open(QIODevice::ReadWrite | QIODevice::Text)) {
		//qDebug() << "Cannot open file for reading:" << filePath;
		return;
	}

	QTextStream out(&fileDest);
	out.setGenerateByteOrderMark(true);     // 设置编码带Bom
	out.setCodec("UTF-8");
	
	for (QFileInfo info : listInfo)
	{
		if (info.isDir())
			continue;
		else if (info.isFile() && (info.absoluteFilePath().contains(".h") || info.absoluteFilePath().contains(".cpp")))
		{
			QString strFile = info.absoluteFilePath();
			QString strFileName = info.fileName();
			QFile file(strFile);
			if (file.open(QIODevice::ReadOnly | QIODevice::Text))
			{
				QTextStream in(&file);
				out << QString("文件:") << strFileName << "\n";
				out << in.readAll().toUtf8() << "\n\n";
				file.close();
			}
		}
	}

	fileDest.close();
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
	qRegisterMetaType<ProjectInfo>("ProjectInfo");

	loadFileToText("E:/Code-Persion/ProjectManage/ProjectManage_Server/src/ProjectManage_Server","E:/Code-Persion/ProjectManage/code_Server.txt");

    MainWindow w;
    return a.exec();
}
