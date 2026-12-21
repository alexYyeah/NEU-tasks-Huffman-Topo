#include "window.h"
#include "input.h"
#include <QFileDialog>
#include <QInputDialog>
#include <QMessageBox>
#include <QTimer>
#include <QApplication>
#include <QClipboard>
#include <QGraphicsItem>
#include <QSvgRenderer>
#include <QTemporaryDir>
#include <QTest>
#include <iostream>

#define CHECK(expr) do{ if(!(expr)){ std::cerr<<#expr<<" failed\n"; return 1; } }while(false)

int main(int argc,char* argv[]){
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication app(argc,argv);
    app.setStyle("Fusion");
    a5::Window window;
    window.show();
    app.processEvents();
    auto input=window.findChild<QLineEdit*>();
    auto table=window.findChild<QTableWidget*>();
    auto view=window.findChild<QGraphicsView*>();
    CHECK(input&&table&&view);
    auto paste=[&](QString text){
        app.clipboard()->setText(text);
        input->selectAll();
        input->paste();
        app.processEvents();
    };
    paste("AAAABBC");
    CHECK(table->rowCount()==3);
    CHECK(table->item(0,3)->text()=="1");
    CHECK(table->item(1,3)->text()=="01");
    CHECK(table->item(2,3)->text()=="00");
    for(auto item:view->scene()->items()){
        if(item->data(0).toInt()=='C'){
            auto point=view->mapFromScene(item->sceneBoundingRect().center());
            QTest::mouseClick(view->viewport(),Qt::LeftButton,Qt::NoModifier,point);
            break;
        }
    }
    CHECK(table->currentRow()==2);
    QTemporaryDir dir;
    auto path=dir.filePath("树.svg");
    static_cast<a5::TreeView*>(view)->saveSvg(path);
    CHECK(QSvgRenderer(path).isValid());
    paste("AAAAA");
    CHECK(table->rowCount()==1&&table->item(0,3)->text()=="0");
    input->selectAll();
    QTest::keyClick(input,Qt::Key_Backspace);
    CHECK(table->rowCount()==0);
    paste("中文中文");
    CHECK(table->rowCount()==6);
    for(int i=0;i<6;i++) CHECK(table->item(i,2)->text()=="2");
    auto fileAction=[&](QString button,QString name){
        auto path=dir.filePath(name);
        for(auto item:window.findChildren<QPushButton*>()){
            if(item->text()!=button) continue;
            QTimer dialogs;
            QObject::connect(&dialogs,&QTimer::timeout,[&]{
                auto modal=app.activeModalWidget();
                if(auto dialog=qobject_cast<QFileDialog*>(modal)){
                    dialog->setDirectory(dir.path());
                    dialog->findChild<QLineEdit*>()->setText(name);
                    static_cast<QDialog*>(dialog)->accept();
                }else if(auto message=qobject_cast<QMessageBox*>(modal)){
                    message->accept();
                }
            });
            dialogs.start(20);
            item->click();
            return QFileInfo::exists(path);
        }
        return false;
    };
    CHECK(fileAction("压缩为 .huf","中文.huf"));
    paste("AB");
    CHECK(fileAction("打开压缩包","中文.huf"));
    CHECK(table->rowCount()==6&&input->text().isEmpty());
    for(auto item:window.findChildren<QPushButton*>()){
        if(item->text()!="修改频率") continue;
        QTimer edits;
        QObject::connect(&edits,&QTimer::timeout,[&]{
            auto dialog=qobject_cast<QInputDialog*>(app.activeModalWidget());
            if(!dialog) return;
            if(dialog->inputMode()==QInputDialog::TextInput) dialog->setTextValue("+3");
            dialog->accept();
        });
        edits.start(20);
        item->click();
    }
    CHECK(table->item(0,2)->text()=="5");
    CHECK(fileAction("解压到…","还原.txt"));
    CHECK(a5::readFile(dir.filePath("还原.txt").toStdString())==a5::textToBytes("中文中文"));
    a5::FrequencyTable freq;
    freq.fill(1);
    auto& canvas=*static_cast<a5::TreeView*>(view);
    canvas.display(a5::BuildHuffmanT(freq));
    canvas.highlight(255,true);
    CHECK(canvas.transform().m11()>0.5);
    canvas.fit();
    CHECK(canvas.transform().m11()<0.1);
    return 0;
}
