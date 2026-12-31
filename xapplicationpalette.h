// SPDX-License-Identifier: MIT
// Author: horsicq <horsicq@gmail.com>
#ifndef XAPPLICATIONPALETTE_H
#define XAPPLICATIONPALETTE_H

#include <QApplication>
#include <QPalette>
#include <QStyle>
#include <QStyleFactory>

// Explicit modes use Fusion because native styles can ignore QPalette roles.
// Keep the platform palette separately so returning to System is reversible.
class XApplicationPalette : public QObject {
public:
    explicit XApplicationPalette(QApplication *app) : QObject(app), m_app(app), m_system(app->palette()), m_nativeStyle(app->style()->objectName())
    {
        connect(app, &QApplication::paletteChanged, this, [this](const QPalette &palette) {
            if (!m_applying) {
                m_system = palette;
                if (m_forced) {
                    apply(m_mode, m_style);
                }
            }
        });
    }

    void apply(const QString &mode, const QString &style)
    {
        m_mode = mode;
        m_style = style;
        m_forced = mode == "light" || mode == "dark";
        m_applying = true;
        const QString target = m_forced ? "Fusion" : (style.isEmpty() ? m_nativeStyle : style);
        if (m_app->style()->objectName().compare(target, Qt::CaseInsensitive) != 0) {
            if (QStyle *next = QStyleFactory::create(target)) {
                m_app->setStyle(next);
            }
        }
        m_app->setPalette(m_forced ? explicitPalette(mode == "dark") : m_system);
        m_applying = false;
    }

    static QPalette explicitPalette(bool dark)
    {
        QStyle *fusion = QStyleFactory::create("Fusion");
        QPalette palette = fusion->standardPalette();
        delete fusion;
        // Set the light roles explicitly as well, even on a dark desktop.
        palette.setColor(QPalette::Window, QColor(240, 240, 240));
        palette.setColor(QPalette::WindowText, Qt::black);
        palette.setColor(QPalette::Base, Qt::white);
        palette.setColor(QPalette::AlternateBase, QColor(245, 245, 245));
        palette.setColor(QPalette::Text, Qt::black);
        palette.setColor(QPalette::Button, QColor(240, 240, 240));
        palette.setColor(QPalette::ButtonText, Qt::black);
        palette.setColor(QPalette::ToolTipBase, QColor(255, 255, 220));
        palette.setColor(QPalette::ToolTipText, Qt::black);
        palette.setColor(QPalette::Highlight, QColor(48, 140, 198));
        palette.setColor(QPalette::HighlightedText, Qt::white);
        for (QPalette::ColorRole role : {QPalette::WindowText, QPalette::Text, QPalette::ButtonText}) {
            palette.setColor(QPalette::Disabled, role, QColor(120, 120, 120));
        }
        if (dark) {
            const QColor text(235, 235, 235);
            palette.setColor(QPalette::Window, QColor(45, 45, 45));
            palette.setColor(QPalette::WindowText, text);
            palette.setColor(QPalette::Base, QColor(30, 30, 30));
            palette.setColor(QPalette::AlternateBase, QColor(40, 40, 40));
            palette.setColor(QPalette::Text, text);
            palette.setColor(QPalette::Button, QColor(55, 55, 55));
            palette.setColor(QPalette::ButtonText, text);
            palette.setColor(QPalette::ToolTipBase, QColor(55, 55, 55));
            palette.setColor(QPalette::ToolTipText, text);
            palette.setColor(QPalette::Light, QColor(80, 80, 80));
            palette.setColor(QPalette::Midlight, QColor(65, 65, 65));
            palette.setColor(QPalette::Mid, QColor(35, 35, 35));
            palette.setColor(QPalette::Dark, QColor(20, 20, 20));
            palette.setColor(QPalette::Shadow, Qt::black);
            palette.setColor(QPalette::BrightText, Qt::white);
            palette.setColor(QPalette::Link, QColor(100, 180, 255));
            palette.setColor(QPalette::LinkVisited, QColor(190, 150, 255));
            palette.setColor(QPalette::Highlight, QColor(42, 105, 170));
            palette.setColor(QPalette::HighlightedText, Qt::white);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
            palette.setColor(QPalette::PlaceholderText, QColor(155, 155, 155));
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
            palette.setColor(QPalette::Accent, QColor(100, 180, 255));
#endif
            for (QPalette::ColorRole role : {QPalette::WindowText, QPalette::Text, QPalette::ButtonText}) {
                palette.setColor(QPalette::Disabled, role, QColor(135, 135, 135));
            }
            palette.setColor(QPalette::Disabled, QPalette::Highlight, QColor(65, 65, 65));
            palette.setColor(QPalette::Disabled, QPalette::HighlightedText, QColor(180, 180, 180));
        }
        return palette;
    }

private:
    QApplication *m_app;
    QPalette m_system;
    QString m_nativeStyle;
    QString m_mode;
    QString m_style;
    bool m_applying = false;
    bool m_forced = false;
};

#endif
