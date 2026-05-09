#include "widget.h"
#include "ui_widget.h"

#include <QFileDialog>
#include <QDebug>
#include <QMessageBox>
#include <QShortcut>
#include <QWheelEvent>



Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    // 安装事件过滤器，让当前Widget对象监听textEdit控件的所有事件
    ui->textEdit->installEventFilter(this);

    // 创建快捷键
    // Ctrl+O 打开文件
    QShortcut *shortcutOpen = new QShortcut(QKeySequence(tr("Ctrl+O", "File|Open")), this);
    // Ctrl+S 保存文件
    QShortcut *shortcutSave = new QShortcut(QKeySequence(tr("Ctrl+S", "File|Save")), this);
    // Ctrl+Shift+= 放大字体
    QShortcut *shortcutZoomIn = new QShortcut(QKeySequence(tr("Ctrl+Shift+=", "File|ZoomIn")), this);
    // Ctrl+Shift+- 缩小字体
    QShortcut *shortcutZoomOut = new QShortcut(QKeySequence(tr("Ctrl+Shift+-", "File|ZoomOut")), this);

    // 连接快捷键信号
    connect(shortcutOpen, &QShortcut::activated, [=]() {
        on_btnFileOpen_clicked();
    });

    connect(shortcutSave, &QShortcut::activated, [=]() {
        on_btnSave_clicked();
    });

    connect(shortcutZoomIn, &QShortcut::activated, [=]() {
        zoomIn();
    });

    connect(shortcutZoomOut, &QShortcut::activated, [=]() {
        zoomOut();
    });

    // 设置窗口的主布局为垂直布局（让控件随窗口大小自动调整）
    this->setLayout(ui->verticalLayout);

    // 连接下拉框信号：当下拉选项改变时，触发自定义槽函数
    connect(ui->comboBox, SIGNAL(currentIndexChanged(int)), this, SLOT(onCurrentIndexChanged(int)));

    // 连接光标位置变化信号：当文本编辑器光标移动时，更新状态栏显示
    connect(ui->textEdit, SIGNAL(cursorPositionChanged()), this, SLOT(onCursorPositionChanged()));
}

Widget::~Widget()
{
    delete ui;
}

void Widget::zoomIn()
{
    // 获取textEdit当前的字体信息
    QFont font = ui->textEdit->font();

    // 获取当前字体的大小（以点为单位）
    int fontSize = font.pointSize();
    if (fontSize == -1) return;  // 如果获取失败（-1表示像素大小），则返回

    // 字体大小+1，实现放大效果
    int newFontSize = fontSize + 1;
    font.setPointSize(newFontSize);
    ui->textEdit->setFont(font);
}

void Widget::zoomOut()
{
    // 获取textEdit当前的字体信息
    QFont font = ui->textEdit->font();

    // 获取当前字体的大小
    int fontSize = font.pointSize();
    if (fontSize == -1) return;  // 获取失败则返回

    // 字体大小-1，实现缩小效果
    int newFontSize = fontSize - 1;
    font.setPointSize(newFontSize);
    ui->textEdit->setFont(font);
}

bool Widget::eventFilter(QObject *watched, QEvent *event)
{
    // 判断事件类型是否为鼠标滚轮事件
    if (event->type() == QEvent::Wheel) {
        // 检查是否按住了Ctrl键
        if (QGuiApplication::keyboardModifiers() == Qt::ControlModifier) {
            // 将QEvent转换为QWheelEvent，获取滚轮详细信息
            QWheelEvent *wheelEvent = dynamic_cast<QWheelEvent*>(event);

            if (wheelEvent) {
                // angleDelta().y() > 0 表示向前滚动（远离用户）
                if (wheelEvent->angleDelta().y() > 0) {
                    zoomIn();   // 向前滚动 → 放大
                }
                // angleDelta().y() < 0 表示向后滚动（靠近用户）
                else if (wheelEvent->angleDelta().y() < 0) {
                    zoomOut();  // 向后滚动 → 缩小
                }
            }
            return true;    // 事件已处理，不再传递
        }
        return false;       // 没有按住Ctrl键，继续传递
    }

    // 其他事件交给父类处理
    return QWidget::eventFilter(watched, event);
}

void Widget::on_btnFileOpen_clicked()
{
    // 打开文件对话框，获取用户选择的文件路径
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"),
                                                    "D:/QT/",
                                                    tr("Text (*.txt)"));

    if (fileName.isEmpty()) return;  // 用户取消选择

    // 清空文本编辑器
    ui->textEdit->clear();

    // 设置要操作的文件
    file.setFileName(fileName);

    // 以读写、文本模式打开文件
    if (!file.open(QIODevice::ReadWrite | QIODevice::Text)) {
        qDebug() << "file open error";
        return;
    }

    // 设置窗口标题为"文件名 - MyNoteBook"
    this->setWindowTitle(fileName + " - MyNoteBook");

    // 创建文本流用于读取文件
    QTextStream in(&file);

    // 获取下拉框选择的编码格式
    QString str = ui->comboBox->currentText();
    const char* c_str = str.toStdString().c_str();
    in.setCodec(c_str);

    // 逐行读取文件内容并添加到文本编辑器
    while (!in.atEnd()) {
        QString context = in.readLine();
        ui->textEdit->append(context);
    }
}

void Widget::on_btnSave_clicked()
{
    // 如果文件未打开（新文件）
    if (!file.isOpen()) {
        // 弹出保存文件对话框，获取保存路径
        QString fileName = QFileDialog::getSaveFileName(this, tr("Save File"),
                                                        "D:/QT/untitled.txt",
                                                        tr("Text (*.txt *.doc)"));

        if (fileName.isEmpty()) return;  // 用户取消保存

        file.setFileName(fileName);

        // 以只写、文本模式打开文件
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            qDebug() << "file open error";
            return;
        }
        this->setWindowTitle(fileName + " - MyNoteBook");
    }

    // 创建文本流用于写入文件
    QTextStream out(&file);
    // 设置编码格式
    out.setCodec(ui->comboBox->currentText().toStdString().c_str());
    // 获取文本编辑器的所有内容
    QString context = ui->textEdit->toPlainText();
    out << context;
}

void Widget::on_btnClose_clicked()
{
    // 弹出警告对话框，询问是否保存修改
    int ret = QMessageBox::warning(this, tr("MyNoteBook Notice:"),
                                   tr("The document has been modified.\n"
                                      "Do you want to save your changes?"),
                                   QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel,
                                   QMessageBox::Save);

    switch (ret) {
    case QMessageBox::Save:
        // 用户点击保存：调用保存函数
        on_btnSave_clicked();
        qDebug() << "QMessageBox::Save:";
        break;
    case QMessageBox::Discard:
        // 用户点击不保存：清空编辑器，关闭文件，重置窗口标题
        ui->textEdit->clear();
        if (file.isOpen()) {
            file.close();
            this->setWindowTitle("MyNoteBook");
        }
        qDebug() << "QMessageBox::Discard:";
        break;
    case QMessageBox::Cancel:
        // 用户点击取消：什么都不做
        qDebug() << "QMessageBox::Cancel:";
        break;
    default:
        break;
    }
}

void Widget::onCurrentIndexChanged(int index)
{
    Q_UNUSED(index);  // 避免未使用参数警告

    qDebug() << "currentItSignal";
    ui->textEdit->clear();

    if (file.isOpen()) {
        qDebug() << "file is Open";
        QTextStream in(&file);

        // 设置新的编码格式
        in.setCodec(ui->comboBox->currentText().toStdString().c_str());
        file.seek(0);  // 将文件指针移到开头

        // 重新读取文件内容
        while (!in.atEnd()) {
            QString context = in.readLine();
            ui->textEdit->append(context);
        }
    }
}

void Widget::onCursorPositionChanged()
{
    // 获取当前光标对象
    QTextCursor cursor = ui->textEdit->textCursor();

    // 获取光标所在行号（blockNumber从0开始，所以要+1）
    QString blockNum = QString::number(cursor.blockNumber() + 1);
    // 获取光标所在列号（columnNumber从0开始，所以要+1）
    QString columnNum = QString::number(cursor.columnNumber() + 1);

    // 格式化为"L:行号,C:列号"的字符串
    const QString labelMes = "L:" + blockNum + ",C:" + columnNum + "   ";
    // 更新状态栏标签显示
    ui->labelPosition->setText(labelMes);

    // ===== 设置当前行高亮 =====
    // 存储额外的选区（用于高亮显示）
    QList<QTextEdit::ExtraSelection> extraSelections;
    QTextEdit::ExtraSelection ext;  // 创建一个额外选区对象

    // 1. 获取当前光标位置
    ext.cursor = cursor;

    // 2. 设置高亮颜色（浅灰色）
    QBrush qBrush(Qt::lightGray);
    ext.format.setBackground(qBrush);

    // 3. 配置段属性：让背景色覆盖整行
    ext.format.setProperty(QTextFormat::FullWidthSelection, true);

    // 4. 将高亮设置添加到选区列表
    extraSelections.append(ext);

    // 5. 应用高亮到文本编辑器
    ui->textEdit->setExtraSelections(extraSelections);
}
