#pragma once

#include <QByteArray>
#include <QString>

namespace spacepenguin::PageStyle {

/**
 * The one stylesheet SpacePenguin's own pages share: about: pages, the start
 * page, about:logins, the store and the small pages the browser shows itself
 * (blocked, HTTPS-only, errors). Pages put it in with a marker, as they do the
 * accent colour (Theme::accentCss(), which follows it and overrides --accent).
 *
 * Plain on purpose: solid colours, 1px borders, 6-8px corners, one sans-serif
 * family, no shadows beyond a hairline and no movement but colour changes.
 * Light and dark follow the system unless the window's theme sets
 * <html class="light|dark">.
 */
inline const QString &css()
{
    static const QString style = QStringLiteral(R"CSS(
:root {
  color-scheme: light dark;
  --bg: #f6f7f9; --surface: #ffffff; --hover: #eef0f4; --text: #1b1e25; --muted: #5f6675;
  --line: #e1e4ea; --chip: #eceff4; --accent: #2f5fe0; --on-accent: #ffffff;
  --danger: #c42b2b; --private: #7c4ddb; --warning-bg: #fff7e0; --warning-line: #f0d68a;
  --font: system-ui, -apple-system, BlinkMacSystemFont, Roboto, "Helvetica Neue", sans-serif;
  --mono: ui-monospace, "SF Mono", Menlo, Consolas, "Liberation Mono", monospace;
}
@media (prefers-color-scheme: dark) {
  :root:not(.light) {
    --bg: #121317; --surface: #1b1d23; --hover: #23262d; --text: #e9ebf1; --muted: #9aa1b1;
    --line: #2a2d35; --chip: #23262d; --accent: #82a0ff; --on-accent: #10142a;
    --danger: #ff8a8a; --private: #b48cff; --warning-bg: #2a2416; --warning-line: #5c4a1c;
  }
}
:root.light { color-scheme: light; }
:root.dark {
  color-scheme: dark;
  --bg: #121317; --surface: #1b1d23; --hover: #23262d; --text: #e9ebf1; --muted: #9aa1b1;
  --line: #2a2d35; --chip: #23262d; --accent: #82a0ff; --on-accent: #10142a;
  --danger: #ff8a8a; --private: #b48cff; --warning-bg: #2a2416; --warning-line: #5c4a1c;
}
* { box-sizing: border-box; }
body { margin: 0; background: var(--bg); color: var(--text); font: 15px/1.5 var(--font); }
[hidden] { display: none !important; }

/* Page layout: a header (logo, title, one line of what the page is) and content. */
.page { max-width: 56rem; margin: 0 auto; padding: 32px 24px 48px; }
.page-header { display: flex; align-items: center; gap: 12px; }
.page-header .logo { width: 28px; height: 28px; flex: none; }
h1 { font-size: 24px; line-height: 1.3; font-weight: 600; margin: 0; }
h2 { font-size: 16px; line-height: 1.4; font-weight: 600; margin: 32px 0 8px; }
p { margin: 0 0 12px; }
.lede { color: var(--muted); margin: 4px 0 24px; max-width: 44rem; }
.note { color: var(--muted); font-size: 14px; margin-top: 24px; }
a { color: var(--accent); text-decoration: none; }
a:hover { text-decoration: underline; }

/* A bordered block of content: lists, tables, forms. */
.surface { background: var(--surface); border: 1px solid var(--line); border-radius: 8px; }
.empty { padding: 24px; text-align: center; color: var(--muted); }

/* Buttons: solid for the main action, outlined for the rest. */
.button, button {
  display: inline-flex; align-items: center; justify-content: center; gap: 6px;
  height: 32px; padding: 0 12px; border-radius: 6px; cursor: pointer; white-space: nowrap;
  font: 500 14px/1 var(--font); text-decoration: none;
  background: var(--accent); color: var(--on-accent); border: 1px solid var(--accent);
  transition: background-color 120ms ease, border-color 120ms ease, opacity 120ms ease;
}
.button:hover, button:hover { opacity: 0.9; text-decoration: none; }
.button.secondary, button.secondary {
  background: var(--surface); color: var(--text); border-color: var(--line);
}
.button.secondary:hover, button.secondary:hover { background: var(--hover); opacity: 1; }
.button.small, button.small { height: 28px; padding: 0 10px; font-size: 13px; }
.button.danger, button.danger { color: var(--danger); }

/* Fields: label above, solid border, a plain focus ring. */
label { display: block; font-size: 13px; font-weight: 500; margin: 0 0 4px; }
input, textarea, select {
  font: inherit; color: inherit; background: var(--surface);
  border: 1px solid var(--line); border-radius: 6px; padding: 6px 10px; min-height: 32px;
}
textarea { min-height: 80px; resize: vertical; }
input:focus, textarea:focus, select:focus { border-color: var(--accent); outline: none; }
:focus-visible { outline: 2px solid var(--accent); outline-offset: 2px; }
input:focus-visible, textarea:focus-visible, select:focus-visible { outline-offset: 0; }

table { width: 100%; border-collapse: collapse; }
th, td { text-align: left; vertical-align: top; padding: 8px 12px; border-bottom: 1px solid var(--line); }
thead th { font-size: 13px; font-weight: 500; color: var(--muted); }
tbody tr:last-child td, tbody tr:last-child th { border-bottom: 0; }

code, kbd { font-family: var(--mono); font-size: 0.875em; background: var(--chip); padding: 1px 5px; border-radius: 4px; }
kbd { border: 1px solid var(--line); background: var(--surface); }
pre { font-family: var(--mono); background: var(--chip); padding: 12px 16px; border-radius: 6px; overflow-x: auto; }

/* Small message pages: blocked, HTTPS-only, could not load. */
.message { max-width: 36rem; margin: 0 auto; padding: 15vh 24px 48px; }
.message h1 { margin-bottom: 8px; }
.message .actions { display: flex; flex-wrap: wrap; gap: 8px; margin-top: 24px; }

.toast {
  position: fixed; bottom: 24px; left: 0; right: 0; margin: 0 auto; width: max-content; max-width: 90vw;
  background: var(--text); color: var(--bg); border-radius: 6px; padding: 8px 12px; font-size: 14px;
}
)CSS");
    return style;
}

inline QByteArray cssBytes()
{
    return css().toUtf8();
}

}
