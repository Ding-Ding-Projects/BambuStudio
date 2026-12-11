// Shared by the glass HTML pages. The app sends state through
// window.glassReceive(state); a page sends commands with GlassHost.send().
// Nothing here reads files or the network, and text only ever goes into
// textContent, never into HTML.
(function (global) {
  'use strict';

  function send(command, fields) {
    var message = { command: command };
    if (fields) for (var k in fields) if (Object.prototype.hasOwnProperty.call(fields, k)) message[k] = fields[k];
    if (global.wx && typeof global.wx.postMessage === 'function') global.wx.postMessage(JSON.stringify(message));
  }

  // A plain search ignores case and matches anywhere; a regular expression is
  // used as typed, case-insensitive. A pattern that does not compile matches
  // nothing, and ok is false so the page can say so.
  function matcher(query, regex) {
    if (!query) return { ok: true, test: function () { return true; } };
    if (regex) {
      var re;
      try { re = new RegExp(query, 'i'); } catch (e) { return { ok: false, test: function () { return false; } }; }
      return { ok: true, test: function (text) { return re.test(String(text)); } };
    }
    var needle = String(query).toLowerCase();
    return { ok: true, test: function (text) { return String(text).toLowerCase().indexOf(needle) !== -1; } };
  }

  function format(text, value) { return String(text).replace('%d', String(value)).replace('%s', String(value)); }

  function glyph(code) {
    var n = Number(code);
    return Number.isInteger(n) && n > 0 && n <= 0x10FFFF ? String.fromCodePoint(n) : '';
  }

  // el('div', {class: 'x', 'aria-label': 'y'}, [children or text])
  function el(tag, attrs, children) {
    var node = global.document.createElement(tag);
    if (attrs) for (var k in attrs) {
      if (!Object.prototype.hasOwnProperty.call(attrs, k) || attrs[k] === undefined || attrs[k] === null || attrs[k] === false) continue;
      if (k === 'text') node.textContent = attrs[k];
      else if (k === 'onclick') node.addEventListener('click', attrs[k]);
      else node.setAttribute(k, attrs[k] === true ? '' : String(attrs[k]));
    }
    (children || []).forEach(function (c) {
      if (c === null || c === undefined || c === false) return;
      node.appendChild(typeof c === 'string' ? global.document.createTextNode(c) : c);
    });
    return node;
  }

  function applyTheme(theme) {
    var root = global.document.documentElement;
    root.setAttribute('data-theme', theme === 'dark' ? 'dark' : 'light');
  }

  var api = { send: send, matcher: matcher, format: format, glyph: glyph, el: el, applyTheme: applyTheme };
  if (typeof module !== 'undefined' && module.exports) module.exports = api;
  else global.GlassHost = api;
})(typeof window !== 'undefined' ? window : globalThis);
