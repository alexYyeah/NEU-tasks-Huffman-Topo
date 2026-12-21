#pragma once
#include "tree_view.h"
#include <QWidget>

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>

namespace a5 {

class Window : public QWidget {
public:
    Window();

private:
    void load(Bytes data,const QString& name,bool archive=false);
    void refresh(int preferred=-1);
    void selectByte(int byte);
    void showPath(bool focus);
    void openFile(bool archive);
    void randomData();
    void editFrequency();
    void save(const QString& type);

    Bytes raw;
    FrequencyTable freq{};
    CodeTable codes{};
    HuffmanTree tree{};
    TreeView* view=new TreeView;
    QTableWidget* table=new QTableWidget(0,5);
    QLineEdit* input=new QLineEdit;
    QLabel* source=new QLabel;
    QLabel* stats=new QLabel;
    QLabel* description=new QLabel;
    QLabel* status=new QLabel;
    QPushButton* extract;
};

}
