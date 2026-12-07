#include "aboutdialog.h"
#include "ui_aboutdialog.h"

#include "clientmodel.h"
#include "clientversion.h"

#include <QPixmap>

AboutDialog::AboutDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AboutDialog)
{
    ui->setupUi(this);

    // Ensure the full vertical banner displays cleanly without top/bottom cropping
    QPixmap aboutPix(":/images/about");
    if (!aboutPix.isNull())
    {
        ui->label_4->setPixmap(aboutPix);
        ui->label_4->setMinimumSize(aboutPix.size());
    }

    // Frozen legacy copyrights + 2026 maintenance attribution
    ui->copyrightLabel->setText(
        tr("Copyright") + QString(" &copy; 2009-2014 ") + tr("The Bitcoin developers") + QString("<br>") +
        tr("Copyright") + QString(" &copy; 2013-2014 ") + tr("The RonPaulCoin developers") + QString("<br>") +
        tr("Copyright") + QString(" &copy; 2026 realtrueog.com (RPCFiles)")
    );

    adjustSize();
}

void AboutDialog::setModel(ClientModel *model)
{
    if(model)
    {
        ui->versionLabel->setText(model->formatFullVersion());
    }
}

AboutDialog::~AboutDialog()
{
    delete ui;
}

void AboutDialog::on_buttonBox_accepted()
{
    close();
}
