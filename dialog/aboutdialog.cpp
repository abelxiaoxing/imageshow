#include "aboutdialog.h"
#include "ui_aboutdialog.h"

AboutDialog::AboutDialog(QWidget* parent) :
    QDialog(parent),
    ui(new Ui::AboutDialog)
{
    ui->setupUi(this);
    // 设置字体样式
    QFont font("Microsoft YaHei", 12, QFont::Normal);
    ui->label_Text->setFont(font);
}

AboutDialog::~AboutDialog()
{
    delete ui;
}
