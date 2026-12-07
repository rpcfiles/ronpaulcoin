#include "splashscreen.h"
#include "clientversion.h"
#include "util.h"

#include <algorithm>
#include <QFontMetrics>
#include <QPainter>
#undef loop /* ugh, remove this when the #define loop is gone from util.h */
#include <QApplication>

SplashScreen::SplashScreen(const QPixmap &pixmap, Qt::WindowFlags f) :
    QSplashScreen(pixmap, f | Qt::WindowStaysOnTopHint)
{
    // set reference point, paddings
    int paddingRight            = 16;
    int paddingTopCol2          = 372;
    int line1 = 0;
    int line2 = 16;
    int line3 = 32;

    // define text to place
    QString versionText     = QString("Version %1").arg(QString::fromStdString(FormatFullVersion()));
    QString copyrightText1  = QChar(0xA9)+QString(" 2009-%1 ").arg(COPYRIGHT_YEAR) + QString(tr("The Bitcoin developers"));
    QString copyrightText2  = QChar(0xA9)+QString(" 2011-%1 ").arg(COPYRIGHT_YEAR) + QString(tr("The RonPaulCoin developers"));

    QString fontName        = "Arial";

    // load the bitmap for writing some text over it
    QPixmap newPixmap;
    if(GetBoolArg("-testnet")) {
        newPixmap     = QPixmap(":/images/splash_testnet");
    }
    else {
        newPixmap     = QPixmap(":/images/splash");
    }

    QPainter pixPaint(&newPixmap);
    pixPaint.setPen(QColor(235,235,235));

    // Use pixel-sized fonts + QFontMetrics so right-aligned text never clips at 100%/125%/150% DPI
    QFont copyrightFont(fontName);
    copyrightFont.setPixelSize(13);
    pixPaint.setFont(copyrightFont);
    QFontMetrics fmCopyright = pixPaint.fontMetrics();
#if QT_VERSION >= 0x050B00
    int xCopy1 = std::max(8, newPixmap.width() - paddingRight - fmCopyright.horizontalAdvance(copyrightText1));
    int xCopy2 = std::max(8, newPixmap.width() - paddingRight - fmCopyright.horizontalAdvance(copyrightText2));
#else
    int xCopy1 = std::max(8, newPixmap.width() - paddingRight - fmCopyright.width(copyrightText1));
    int xCopy2 = std::max(8, newPixmap.width() - paddingRight - fmCopyright.width(copyrightText2));
#endif
    pixPaint.drawText(xCopy1, paddingTopCol2 + line1, copyrightText1);
    pixPaint.drawText(xCopy2, paddingTopCol2 + line2, copyrightText2);

    QFont versionFont(fontName);
    versionFont.setPixelSize(11);
    pixPaint.setFont(versionFont);
    QFontMetrics fmVersion = pixPaint.fontMetrics();
#if QT_VERSION >= 0x050B00
    int xVer = std::max(8, newPixmap.width() - paddingRight - fmVersion.horizontalAdvance(versionText));
#else
    int xVer = std::max(8, newPixmap.width() - paddingRight - fmVersion.width(versionText));
#endif
    pixPaint.drawText(xVer, paddingTopCol2 + line3, versionText);

    pixPaint.end();

    this->setPixmap(newPixmap);
}
