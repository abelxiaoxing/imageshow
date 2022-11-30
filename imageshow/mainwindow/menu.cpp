#include "menu.h"
#include "mainwindow.h"
#include "ui_menu.h"
#include "menu.h"
#include <QFileDialog>
#include <QFile>
#include <QImage>
#include <QMainWindow>

extern  QImage image;

Menu::Menu(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Menu)
{
    ui->setupUi(this);
    // 把传过来的父窗口类的指针强制类型转换
    m_parent = static_cast<MainWindow*>(parent);
}


Menu::~Menu()
{
    delete ui;
}


void Menu::on_pushButton_luminance_gain_clicked()
{
    ui->label_img->setPixmap(QPixmap::fromImage(image));
    ui->label_img->resize(ui->label_img->pixmap()->size());
}



void Menu::on_pushButton_R_Gain_clicked()
{

    m_parent->on_doBrightness_triggered();
}

void Menu::on_pushButton_B_Gain_clicked()
{

}

void Menu::on_pushButton_light_color_temperature_clicked()
{

}

void Menu::on_pushButton_sharpness_clicked()
{

}

void Menu::on_pushButton_gamma_clicked()
{

}

void Menu::on_pushButton_backlight_compensation_clicked()
{

}

void Menu::on_pushButton_image_denoising_clicked()
{

}

void Menu::on_pushButton_image_zooming_clicked()
{

}

void Menu::on_pushButton_display_timestamp_clicked()
{

}

void Menu::on_pushButton_time_display_clicked()
{

}

void Menu::on_pushButton_photo_album_clicked()
{

}

void Menu::on_pushButton_button_function_customization_clicked()
{

}

void Menu::on_pushButton_language_settings_clicked()
{

}

void Menu::on_pushButton_formatting_clicked()
{

}

void Menu::on_pushButton_data_setting_clicked()
{

}

void Menu::on_pushButton_factory_data_reset_clicked()
{

}

void Menu::on_pushButton_device_information_clicked()
{

}
