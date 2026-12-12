#include "httpsonly.h"

#include "pagestyle.h"

#include "urlresolver.h"

#include <QCoreApplication>
#include <QSet>

namespace spacepenguin::HttpsOnly {
namespace {

QSet<QString> &allowedHosts()
{
    static QSet<QString> hosts;
    return hosts;
}

QString tr(const char *text)
{
    return QCoreApplication::translate("HttpsOnly", text);
}

} // namespace

bool shouldUpgrade(const QUrl &url)
{
    if (url.scheme().compare(QLatin1String("http"), Qt::CaseInsensitive) != 0)
        return false;
    const QString host = url.host().toLower();
    if (host.isEmpty() || host.endsWith(QLatin1String(".onion")) || UrlResolver::isLocalHost(host))
        return false;
    return !isAllowed(host);
}

QUrl upgraded(const QUrl &url)
{
    QUrl secure = url;
    secure.setScheme(QStringLiteral("https"));
    if (secure.port() == 80)
        secure.setPort(-1);
    return secure;
}

void allow(const QString &host)
{
    allowedHosts().insert(host.toLower());
}

bool isAllowed(const QString &host)
{
    return allowedHosts().contains(host.toLower());
}

void clearAllowed()
{
    allowedHosts().clear();
}

QUrl continueUrl()
{
    return QUrl(QStringLiteral("sp://") + kContinueHost + QStringLiteral("/continue"));
}

QUrl backUrl()
{
    return QUrl(QStringLiteral("sp://") + kContinueHost + QStringLiteral("/back"));
}

QString warningPage(const QUrl &insecureUrl)
{
    QString host = insecureUrl.host();
    if (host.startsWith(QLatin1String("www.")))
        host.remove(0, 4);
    return QStringLiteral(
               "<!doctype html><html lang=\"en\"><head><meta charset=\"utf-8\">"
               "<meta name=\"color-scheme\" content=\"light dark\">"
               "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">"
               "<title>%1</title><style>%9</style></head><body><main class=\"message\">"
               "<h1>%2</h1><p>%3</p><p>%4</p>"
               "<div class=\"actions\"><a class=\"button\" href=\"%8\">%5</a>"
               "<a class=\"button secondary\" href=\"%6\">%7</a></div></main></body></html>")
        .arg(tr("Not secure").toHtmlEscaped(),
             tr("%1 has no secure connection").arg(host).toHtmlEscaped(),
             tr("You turned on HTTPS-only mode, and this site does not offer HTTPS. On an "
                "unencrypted connection, anyone on your network can see and change what you "
                "send and receive, such as passwords.").toHtmlEscaped(),
             tr("If you go on, SpacePenguin loads %1 unencrypted until you quit.")
                 .arg(host).toHtmlEscaped(),
             tr("Go back").toHtmlEscaped(),
             continueUrl().toString(),
             tr("Continue to the insecure site").toHtmlEscaped(),
             backUrl().toString(), PageStyle::css());
}

}
