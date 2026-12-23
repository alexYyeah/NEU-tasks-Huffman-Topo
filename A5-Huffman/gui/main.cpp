#include "window.h"
#include <QApplication>
#include <QStyle>

int main(int argc,char* argv[]){
    QApplication app(argc,argv);
    app.setApplicationName("哈夫曼编码");
    app.setStyle("Fusion");
    app.setPalette(app.style()->standardPalette());
    a5::Window window;
    window.show();
    return app.exec();
}
