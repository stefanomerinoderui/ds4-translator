#ifndef DS4_UI_TRAYHOST_H
#define DS4_UI_TRAYHOST_H

#include <QDBusServiceWatcher>
#include <QObject>
#include <QTimer>

// Finds out whether the session has a tray to put the applet's icon in,
// including one that only appears after this app has started.
//
// That case is the normal one at login: the autostart entry and the panel
// (waybar, a desktop shell...) are launched together, and the applet often
// wins the race. Asking Qt straight away is not just wrong then but wrong for
// good -- Qt checks for a StatusNotifier host once, caches the answer, and
// with "no" falls back to an XEmbed icon that Wayland panels never show. So Qt
// is only asked once a host is known to be there, or once waiting for one has
// given up (sessions with an XEmbed-only tray).
class TrayHost : public QObject {
    Q_OBJECT

public:
    explicit TrayHost(QObject *parent = nullptr);

    bool isAvailable() const { return m_available; }
    // True once the first answer is in: a tray was found, or none turned up
    // within the startup grace period.
    bool isSettled() const { return m_settled; }

    // Checks now and, if there is no tray yet, keeps looking. May emit both
    // signals before returning.
    void start();

signals:
    void availableChanged();
    void settled();

private:
    // Whether a StatusNotifierWatcher is on the session bus with a host (a
    // panel that draws the icons) registered with it -- the same test Qt
    // makes, done here without Qt caching the result.
    static bool statusNotifierHostRegistered();

    void recheck();
    void giveUpWaiting();
    void setAvailable();
    void settle();

    QDBusServiceWatcher m_watcher;
    QTimer m_pollTimer;
    QTimer m_graceTimer;
    bool m_available = false;
    bool m_settled = false;
};

#endif // DS4_UI_TRAYHOST_H
