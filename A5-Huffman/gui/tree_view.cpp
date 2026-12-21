#include "tree_view.h"
#include "file_format.h"
#include <QBuffer>
#include <QGraphicsItem>
#include <QMouseEvent>
#include <QSvgGenerator>
#include <algorithm>
#include <cmath>

namespace a5 {

QString symbol(Byte ch){
    if(ch==' ') return "空格";
    if(ch=='\n') return "\\n";
    if(ch=='\r') return "\\r";
    if(ch=='\t') return "\\t";
    if(ch>32&&ch<127) return QString(QChar(ch));
    return "0x"+QString::number(ch,16).rightJustified(2,'0').toUpper();
}

TreeView::TreeView(){
    setScene(new QGraphicsScene(this));
    setRenderHints(QPainter::Antialiasing|QPainter::TextAntialiasing);
    setDragMode(ScrollHandDrag);
    setTransformationAnchor(AnchorUnderMouse);
    setFrameShape(NoFrame);
}

// 叶子按从左到右的顺序排开，父结点在两个孩子的正中间。
void TreeView::layoutNode(int i,int depth,double& x){
    const auto& node=tree.nodes[i];
    if(node.lchild==-1){
        points[i]={x,depth*123.0};
        x+=112;
    }else{
        layoutNode(node.lchild,depth+1,x);
        layoutNode(node.rchild,depth+1,x);
        points[i]={(points[node.lchild].x()+points[node.rchild].x())/2,depth*123.0};
    }
}

void TreeView::display(const HuffmanTree& next){
    tree=next;
    double x=0;
    if(tree.root!=-1) layoutNode(tree.root,0,x);
    fitting=true;
}

void TreeView::highlight(int byte,bool focus){
    scene()->clear();
    int leaf=-1;
    bool path[MAX_HUFF_NODE]{};
    for(int i=0;i<tree.nodecount;i++){
        if(tree.nodes[i].lchild==-1&&static_cast<Byte>(tree.nodes[i].ch)==byte){
            leaf=i;
            for(int j=i;j!=-1;j=tree.nodes[j].parent) path[j]=true;
            break;
        }
    }
    const QColor teal("#007f74"),ink("#19314a"),white(Qt::white);
    auto label=[&](QPointF point,const QString& text,int size,QColor color,double width){
        QFont font;
        font.setWeight(QFont::DemiBold);
        font.setPixelSize(size);
        auto item=scene()->addSimpleText(text,font);
        item->setBrush(color);
        item->setScale(std::min(1.0,width/item->boundingRect().width()));
        item->setPos(point-item->boundingRect().center()*item->scale());
        return item;
    };
    if(tree.root==-1) label({0,0},"暂无数据，输入文本或打开文件即可生成树图",15,ink,380);
    for(int i=0;i<tree.nodecount;i++){
        int parent=tree.nodes[i].parent;
        if(parent==-1) continue;
        auto a=points[parent],b=points[i];
        QPainterPath branch(a);
        branch.cubicTo(a+QPointF(0,74),b-QPointF(0,74),b);
        scene()->addPath(branch,QPen(path[i]?teal:QColor("#aec1cf"),path[i]?3.5:2));
        auto mid=(a+b)/2;
        scene()->addEllipse(mid.x()-12,mid.y()-12,24,24,
                            QPen(path[i]?teal:QColor("#d2dee8")),path[i]?teal:white);
        label(mid,tree.nodes[parent].lchild==i?"0":"1",15,path[i]?white:ink,18);
    }
    for(int i=0;i<tree.nodecount;i++){
        auto p=points[i];
        const auto& node=tree.nodes[i];
        auto weight=QString::number(node.frequence);
        if(node.lchild!=-1){
            scene()->addEllipse(p.x()-23,p.y()-23,46,46,Qt::NoPen,path[i]?teal:ink)
                   ->setToolTip("权重 "+weight);
            label(p,weight,17,white,38)->setToolTip("权重 "+weight);
        }else{
            Byte ch=static_cast<Byte>(node.ch);
            QPainterPath box;
            box.addRoundedRect(p.x()-37,p.y()-31,74,62,12,12);
            auto tile=scene()->addPath(box,QPen(path[i]?teal:QColor("#afc3d3"),path[i]?2.5:1.5),
                                       path[i]?QColor("#d6f6ee"):white);
            tile->setData(0,int(ch));
            tile->setToolTip(QString("字节 %1  ·  频率 %2").arg(ch).arg(weight));
            label(p-QPointF(0,10),symbol(ch),20,path[i]?teal:ink,64)->setParentItem(tile);
            label(p+QPointF(0,13),weight,14,path[i]?teal:QColor("#536b81"),66)->setParentItem(tile);
        }
    }
    scene()->setSceneRect(scene()->itemsBoundingRect().adjusted(-38,-34,38,34));
    if(fitting) fit();
    if(focus&&leaf!=-1){
        if(transform().m11()<0.55) zoom(0.85/transform().m11());
        ensureVisible(QRectF(points[leaf]-QPointF(40,34),QSizeF(80,68)));
    }
}

void TreeView::fit(){
    fitting=true;
    resetTransform();
    const auto size=sceneRect().size();
    if(size.isEmpty()) return;
    double factor=std::min({1.4,(viewport()->width()-6)/size.width(),(viewport()->height()-6)/size.height()});
    if(factor>0) scale(factor,factor);
    centerOn(sceneRect().center());
}

void TreeView::zoom(double factor){
    fitting=false;
    double current=transform().m11();
    factor=std::clamp(current*factor,0.01,4.0)/current;
    scale(factor,factor);
}

void TreeView::resizeEvent(QResizeEvent* event){
    QGraphicsView::resizeEvent(event);
    if(fitting) fit();
}

void TreeView::wheelEvent(QWheelEvent* event){
    zoom(std::pow(1.2,event->angleDelta().y()/120.0));
    event->accept();
}

void TreeView::mousePressEvent(QMouseEvent* event){
    press=event->pos();
    QGraphicsView::mousePressEvent(event);
}

void TreeView::mouseReleaseEvent(QMouseEvent* event){
    QGraphicsView::mouseReleaseEvent(event);
    if(event->button()!=Qt::LeftButton||(event->pos()-press).manhattanLength()>4) return;
    auto item=itemAt(event->pos());
    while(item&&item->parentItem()) item=item->parentItem();
    if(item&&item->data(0).isValid()&&onPick) onPick(item->data(0).toInt());
}

void TreeView::drawBackground(QPainter* painter,const QRectF& rect){
    painter->fillRect(rect,QColor("#fbfdff"));
    painter->save();
    painter->resetTransform();
    painter->setPen(QPen(QColor("#dbe5ee"),1.5));
    for(int x=12;x<viewport()->width();x+=22)
        for(int y=12;y<viewport()->height();y+=22) painter->drawPoint(x,y);
    painter->restore();
}

void TreeView::saveSvg(const QString& path){
    QBuffer data;
    data.open(QIODevice::WriteOnly);
    QSvgGenerator svg;
    svg.setOutputDevice(&data);
    svg.setViewBox(sceneRect());
    svg.setSize(sceneRect().size().toSize());
    QPainter painter(&svg);
    scene()->render(&painter,sceneRect(),sceneRect());
    painter.end();
    const auto& bytes=data.data();
    writeFile(path.toStdString(),Bytes(bytes.begin(),bytes.end()));
}

}
