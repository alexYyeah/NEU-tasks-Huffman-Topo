#include "window.h"
#include "aux_output.h"
#include "query.h"
#include <QPainter>
#include <stdexcept>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QMessageBox>
#include <QSpinBox>
#include <QVBoxLayout>

namespace a5 {

static int askByte(QWidget* parent,const QString& title,int current){
    QInputDialog dialog(parent);
    dialog.setWindowTitle(title);
    dialog.setLabelText("十进制字节值（0 到 255）");
    dialog.setInputMode(QInputDialog::IntInput);
    dialog.setIntRange(0,255);
    dialog.setIntValue(current);
    dialog.setOkButtonText("确定");
    dialog.setCancelButtonText("取消");
    return dialog.exec()==QDialog::Accepted?dialog.intValue():-1;
}

Window::Window(){
    QPixmap logo(96,96);
    logo.fill(Qt::transparent);
    QPainter pen(&logo);
    pen.setRenderHint(QPainter::Antialiasing);
    pen.setPen(Qt::NoPen);
    pen.setBrush(QColor("#007f74"));
    pen.drawRoundedRect(0,0,96,96,24,24);
    pen.setPen(QPen(Qt::white,6));
    pen.drawPolyline(QPolygon{{24,69},{24,47},{72,47},{72,69}});
    pen.drawLine(48,47,48,24);
    pen.setBrush(Qt::white);
    for(auto p:QPolygon{{24,69},{72,69},{48,24}}) pen.drawEllipse(p,7,7);
    pen.end();
    setWindowIcon(logo);
    setWindowTitle("哈夫曼编码");
    resize(1180,760);
    setMinimumSize(990,640);
    setObjectName("workspace");
    setStyleSheet(R"(
        QWidget { color:#19314a; font-size:14px; }
        QWidget#workspace { background:#eff4f8; }
        QFrame#card, QFrame#bar { background:white; border:1px solid #dce5ee; border-radius:14px; }
        QFrame#bar { border-radius:0; }
        QLabel#brand { font-size:22px; font-weight:700; }
        QLabel#title { font-size:17px; font-weight:600; }
        QLabel#hint { color:#526a7f; font-size:13px; }
        QLabel#detail { background:#e6f7f3; color:#006b61; padding:12px; border-radius:8px; font-weight:600; }
        QPushButton, QLineEdit, QSpinBox { background:white; border:1px solid #cfdae5; border-radius:7px; padding:7px 12px; min-height:18px; }
        QPushButton:hover { background:#edf6f7; border-color:#81b5b3; }
        QPushButton:pressed { background:#c9ece6; }
        QPushButton:disabled { color:#899baa; background:#f5f7fa; }
        QPushButton#primary { background:#007f74; color:white; border-color:#007f74; font-weight:600; }
        QPushButton#primary:hover { background:#00685f; }
        QLineEdit:focus { border-color:#007f74; }
        QTableWidget { background:white; border:none; selection-background-color:#d6f6ee; selection-color:#00665d; outline:none; }
        QHeaderView::section { background:#f2f6fa; color:#526a7f; border:none; padding:8px 0; font-size:13px; }
        QTableWidget::item { border-bottom:1px solid #edf2f6; }
    )");
    auto root=new QVBoxLayout(this);
    root->setContentsMargins(0,0,0,14);
    root->setSpacing(14);
    auto label=[](QString text,QString style){
        auto item=new QLabel(text);
        item->setObjectName(style);
        return item;
    };
    auto button=[this](QBoxLayout* row,QString text,auto action){
        auto item=new QPushButton(text);
        item->setCursor(Qt::PointingHandCursor);
        row->addWidget(item);
        connect(item,&QPushButton::clicked,this,[this,action]{
            try{
                action();
            }catch(const std::exception& error){
                QMessageBox::warning(this,"操作失败",QString::fromUtf8(error.what()));
            }
        });
        return item;
    };
    auto bar=new QFrame;
    bar->setObjectName("bar");
    auto menu=new QHBoxLayout(bar);
    menu->setContentsMargins(24,15,24,15);
    menu->setSpacing(10);
    auto icon=new QLabel;
    icon->setPixmap(windowIcon().pixmap(36,36));
    menu->addWidget(icon);
    menu->addWidget(label("哈夫曼编码","brand"));
    menu->addStretch();
    button(menu,"打开文件",[this]{openFile(false);});
    button(menu,"随机数据",[this]{randomData();});
    button(menu,"打开压缩包",[this]{openFile(true);});
    extract=button(menu,"解压到…",[this]{save("解压");});
    extract->setToolTip("先打开 .huf 压缩包，再选择还原位置");
    button(menu,"压缩为 .huf",[this]{save("压缩");})->setObjectName("primary");
    root->addWidget(bar);

    auto text=new QHBoxLayout;
    text->setContentsMargins(24,0,24,0);
    text->setSpacing(14);
    text->addWidget(label("输入文本","title"));
    input->setPlaceholderText("在这里输入文本，实时生成哈夫曼树");
    input->setMaxLength(int(maxRawBytes)+1);
    input->setClearButtonEnabled(true);
    text->addWidget(input,1);
    text->addWidget(label("按 UTF-8 字节编码  ·  上限 4 MiB","hint"));
    root->addLayout(text);
    auto panels=new QHBoxLayout;
    panels->setContentsMargins(22,0,22,0);
    panels->setSpacing(16);
    root->addLayout(panels,1);
    auto card=[panels](int stretch){
        auto frame=new QFrame;
        frame->setObjectName("card");
        panels->addWidget(frame,stretch);
        auto box=new QVBoxLayout(frame);
        box->setContentsMargins(16,14,16,14);
        box->setSpacing(12);
        return box;
    };
    auto left=card(1);
    auto tools=new QHBoxLayout;
    tools->addWidget(label("哈夫曼树","title"));
    tools->addStretch();
    button(tools,"−",[this]{view->zoom(0.8);});
    button(tools,"+",[this]{view->zoom(1.25);});
    button(tools,"适应窗口",[this]{view->fit();});
    button(tools,"导出 SVG",[this]{save("树图");});
    left->addLayout(tools);
    left->addWidget(view,1);
    auto caption=new QHBoxLayout;
    stats->setObjectName("hint");
    caption->addWidget(stats);
    caption->addStretch();
    caption->addWidget(label("左 0  右 1   ·   点击叶子查看路径","hint"));
    left->addLayout(caption);

    auto right=card(0);
    right->parentWidget()->setFixedWidth(374);
    auto title=new QHBoxLayout;
    title->addWidget(label("编码表","title"));
    title->addStretch();
    button(title,"导出码表",[this]{save("码表");});
    right->addLayout(title);
    table->setHorizontalHeaderLabels({"符号","字节","频率","编码","码长"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->hide();
    table->verticalHeader()->setDefaultSectionSize(39);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setShowGrid(false);
    table->setWordWrap(false);
    right->addWidget(table,1);
    description->setObjectName("detail");
    description->setTextFormat(Qt::PlainText);
    description->setWordWrap(true);
    description->setTextInteractionFlags(Qt::TextSelectableByMouse);
    right->addWidget(description);
    auto edits=new QHBoxLayout;
    button(edits,"查询字节",[this]{
        int ch=askByte(this,"查询字节",65);
        if(ch>=0) selectByte(ch);
    });
    button(edits,"修改频率",[this]{editFrequency();});
    right->addLayout(edits);

    auto footer=new QHBoxLayout;
    footer->setContentsMargins(24,0,24,0);
    source->setTextFormat(Qt::PlainText);
    source->setObjectName("hint");
    status->setObjectName("hint");
    status->setTextFormat(Qt::PlainText);
    footer->addWidget(source);
    footer->addStretch();
    footer->addWidget(status);
    root->addLayout(footer);
    connect(table,&QTableWidget::currentCellChanged,this,[this]{showPath(true);});
    view->onPick=[this](int ch){selectByte(ch);};
    connect(input,&QLineEdit::textEdited,this,[this](const QString& value){
        if(value.toUtf8().size()>int(maxRawBytes)){
            input->undo();
            QMessageBox::warning(this,"文本过长","原文不能超过 4 MiB");
            return;
        }
        load(textToBytes(value.toStdString()),"输入文本");
    });
    input->setText("HUFFMAN");
    load(textToBytes(input->text().toStdString()),"输入文本");
}

void Window::load(Bytes data,const QString& name,bool archive){
    raw=std::move(data);
    CountFrequence(std::string(raw.begin(),raw.end()),freq);
    codes=rebuildCodeTable(freq,tree);
    extract->setEnabled(archive);
    source->setText(QString("%1   ·   %2 字节").arg(name).arg(raw.size()));
    status->setText("滚轮缩放  ·  拖动画布平移");
    refresh();
}

void Window::refresh(int preferred){
    view->display(tree);
    const auto rows=query_all(freq,codes);
    int selected=0;
    {
        QSignalBlocker block(table);
        table->clearContents();
        table->setRowCount(int(rows.size()));
        for(int i=0;i<int(rows.size());i++){
            const auto& r=rows[i];
            if(r.ch==preferred) selected=i;
            QStringList values={symbol(r.ch),QString::number(r.ch),QString::number(r.frequency),
                                QString::fromStdString(r.code),QString::number(r.code.size())};
            for(int j=0;j<5;j++){
                auto cell=new QTableWidgetItem(values[j]);
                cell->setTextAlignment(Qt::AlignCenter);
                cell->setToolTip(values[j]);
                table->setItem(i,j,cell);
            }
        }
        if(!rows.empty()) table->setCurrentCell(selected,0);
    }
    stats->setText(QString("%1 种字节   ·   %2 个结点").arg(rows.size()).arg(tree.nodecount));
    showPath(false);
}

void Window::selectByte(int byte){
    for(int i=0;i<table->rowCount();i++){
        if(table->item(i,1)->text().toInt()==byte){
            if(i==table->currentRow()) showPath(true);
            else table->setCurrentCell(i,0);
            table->scrollToItem(table->item(i,0));
            return;
        }
    }
    QMessageBox::information(this,"查询字节",QString("字节 %1 未出现，没有对应编码。").arg(byte));
}

void Window::showPath(bool focus){
    int row=table->currentRow();
    int byte=row<0?-1:table->item(row,1)->text().toInt();
    view->highlight(byte,focus);
    if(byte<0){
        description->setText("当前码表为空");
        return;
    }
    auto code=QString::fromStdString(codes[byte]);
    description->setText(QString("%1   ·   频率 %2   ·   %3 位\n编码    %4")
                         .arg(symbol(byte)).arg(freq[byte]).arg(code.size()).arg(code));
}

void Window::openFile(bool archive){
    auto path=QFileDialog::getOpenFileName(this,archive?"打开压缩包":"打开原文文件",{},
                                           archive?"哈夫曼压缩包 (*.huf)":"所有文件 (*)");
    if(path.isEmpty()) return;
    auto name=QFileInfo(path).fileName();
    auto shortName=fontMetrics().elidedText(name,Qt::ElideMiddle,230);
    if(archive){
        HufHeader header;
        Bytes payload;
        auto decoded=readHufFile(path.toStdString(),header,payload);
        load(Bytes(decoded.begin(),decoded.end()),"压缩包 "+shortName,true);
        auto size=QFileInfo(path).size();
        auto ratio=raw.empty()?QString("N/A"):QString::number(size*100.0/raw.size(),'f',2)+"%";
        status->setText(QString("压缩包 %1 字节   ·   压缩率 %2   ·   补位 %3").arg(size).arg(ratio).arg(header.pad));
    }else{
        load(readFile(path.toStdString(),maxRawBytes),"文件 "+shortName);
    }
    input->setText({});
}

void Window::randomData(){
    QDialog dialog(this);
    dialog.setWindowTitle("生成随机数据");
    QFormLayout form(&dialog);
    QSpinBox length;
    length.setRange(0,int(maxRawBytes));
    length.setValue(100);
    QLineEdit pool("ABCDEF");
    form.addRow("长度（字节）",&length);
    form.addRow("非空字节池",&pool);
    QDialogButtonBox actions(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
    actions.button(QDialogButtonBox::Ok)->setText("生成");
    actions.button(QDialogButtonBox::Cancel)->setText("取消");
    form.addRow(&actions);
    connect(&actions,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);
    connect(&actions,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
    if(dialog.exec()!=QDialog::Accepted) return;
    load(generateRandomData(length.value(),pool.text().toStdString()),"随机数据");
    input->setText({});
}

void Window::editFrequency(){
    bool ok;
    int row=table->currentRow();
    int current=row<0?65:table->item(row,1)->text().toInt();
    int byte=askByte(this,"修改频率",current);
    if(byte<0) return;
    auto prompt=QString("%1 的当前频率为 %2，输入新频率或增减量（如 +2、-1）。\n仅更新树和码表，压缩仍使用原始数据。")
                .arg(symbol(byte)).arg(freq[byte]);
    QInputDialog edit(this);
    edit.setWindowTitle("修改频率");
    edit.setLabelText(prompt);
    edit.setTextValue(QString::number(freq[byte]));
    edit.setOkButtonText("更新");
    edit.setCancelButtonText("取消");
    if(edit.exec()!=QDialog::Accepted) return;
    auto value=edit.textValue().trimmed();
    bool add=value.startsWith('+'),sub=value.startsWith('-');
    auto digits=value.mid(add||sub?1:0);
    auto number=digits.toULongLong(&ok);
    if(!ok||digits.contains('+')||digits.contains('-')) throw std::invalid_argument("请输入有效的非负整数或带符号的增减量");
    auto result=add?increment_frequency(freq,byte,number,tree):
                sub?decrement_frequency(freq,byte,number,tree):
                    update_frequency(freq,byte,number,tree);
    if(!result.changed) return;
    freq=result.frequencies;
    codes=std::move(result.codes);
    refresh(byte);
    status->setText("频率已修改，仅影响树和码表。压缩、解压仍使用原始数据。");
}

void Window::save(const QString& type){
    QString suffix=type=="压缩"?".huf":type=="码表"?".tsv":type=="树图"?".svg":"";
    auto path=QFileDialog::getSaveFileName(this,type,type=="解压"?"restored.bin":"huffman"+suffix,
                                            suffix.isEmpty()?"所有文件 (*)":type+" (*"+suffix+")",
                                            nullptr,QFileDialog::DontConfirmOverwrite);
    if(path.isEmpty()) return;
    if(!path.endsWith(suffix,Qt::CaseInsensitive)) path+=suffix;
    if(type=="压缩") compressBytes(raw,path.toStdString());
    else if(type=="解压") writeFile(path.toStdString(),raw);
    else if(type=="码表") saveCodeTable(path.toStdString(),freq,codes);
    else view->saveSvg(path);
    QMessageBox::information(this,"保存成功",QString("已保存到 %1\n文件大小 %2 字节").arg(path).arg(QFileInfo(path).size()));
}

}
