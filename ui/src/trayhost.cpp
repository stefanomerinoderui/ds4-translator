#include "trayhost.h"

#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusInterface>
#include <QGuiApplication>
#include <QSystemTrayIcon>
#include <QVariant>

namespace {

const char *const kWatcherService = "org.kde.StatusNotifierWatcher";
const char *const kWatcherPath = "/StatusNotifierWatcher";

// A panel registers its watcher first and its host a moment later, and only
// the second is announced in a way that is awkward to subscribe to before the
// watcher exists; a short poll covers both while the session starts.
constexpr int kPollIntervalMs = 500;
// How long a login may take to bring the panel up before the applet stops
// waiting and opens its window instead, so it is never left unreachable.
constexpr int kStartupGraceMs = 15000;
// A hung watcher must not freeze the app; the property is local and cheap.
constexpr int kDbusTimeoutMs = 500;

} // namespace

TrayHost::TrayHost(QObject *parent)
    : QObject(parent),
      m_watcher(QLatin1String(kWatcherService), QDBusConnection::sessionBus(),
                QDBusServiceWatcher::WatchForRegistration) {
    // Also covers a panel started (or restarted) long after the grace period.
    connect(&m_watcher, &QDBusServiceWatcher::serviceRegistered, this, [this]() {
        if (m_available) {
            return;
        }
        m_pollTimer.start();
        m_graceTimer.start();
        recheck();
    });

    m_pollTimer.setInterval(kPollIntervalMs);
    connect(&m_pollTimer, &QTimer::timeout, this, &TrayHost::recheck);

    m_graceTimer.setSingleShot(true);
    m_graceTimer.setInterval(kStartupGraceMs);
    connect(&m_graceTimer, &QTimer::timeout, this, &TrayHost::giveUpWaiting);
}

bool TrayHost::statusNotifierHostRegistered() {
    QDBusConnection bus = QDBusConnection::sessionBus();
    if (!bus.isConnected() || !bus.interface() ||
        !bus.interface()->isServiceRegistered(QLatin1String(kWatcherService))) {
        return false;
    }
    QDBusInterface watcher(QLatin1String(kWatcherService), QLatin1String(kWatcherPath),
                           QLatin1String(kWatcherService), bus);
    watcher.setTimeout(kDbusTimeoutMs);
    return watcher.isValid() && watcher.property("IsStatusNotifierHostRegistered").toBool();
}

void TrayHost::start() {
    recheck();
    if (!m_available) {
        m_pollTimer.start();
        m_graceTimer.start();
    }
}

void TrayHost::recheck() {
    if (m_available || !statusNotifierHostRegistered()) {
        return;
    }
    // A host is up, so Qt's own (cached) check now gives the right answer.
    if (QSystemTrayIcon::isSystemTrayAvailable()) {
        setAvailable();
    }
}

void TrayHost::giveUpWaiting() {
    // No StatusNotifier host. On X11 the last chance is an XEmbed tray, which
    // only Qt can detect -- and asking caches its answer, which is why it
    // waited. Wayland has no XEmbed, so Qt is left unasked there and a panel
    // started later can still be picked up.
    if (!m_available && QGuiApplication::platformName() == QLatin1String("xcb") &&
        QSystemTrayIcon::isSystemTrayAvailable()) {
        setAvailable();
        return;
    }
    // Keep watching for a panel that appears later, without polling.
    m_pollTimer.stop();
    settle();
}

void TrayHost::setAvailable() {
    m_available = true;
    m_pollTimer.stop();
    m_graceTimer.stop();
    emit availableChanged();
    settle();
}

void TrayHost::settle() {
    if (m_settled) {
        return;
    }
    m_settled = true;
    emit settled();
}
