// The Local tools page drawn as glass HTML. Same content and commands as the
// native LocalToolsHubPanel; the app sends the state, this draws it.
(function () {
  'use strict';
  var H = window.GlassHost;
  var el = H.el;
  var state = null;
  var $ = function (id) { return document.getElementById(id); };
  var S = function (key) { return (state && state.strings && state.strings[key]) || ''; };
  var regexOn = false;

  function iconButton(code, label, onclick, disabled) {
    return el('button', { class: 'bs-iconbtn', type: 'button', 'aria-label': label, title: label, disabled: disabled, onclick: onclick },
      [el('span', { class: 'gh-btn-glyph', 'aria-hidden': 'true', text: H.glyph(code) })]);
  }

  function card(c) {
    var ready = !c.reason;
    var actions = [];
    if (ready) actions.push(el('button', { class: 'bs-btn bs-btn--tonal', type: 'button', 'aria-label': H.format(S('open_named'), c.title), text: S('open'),
      onclick: function () { H.send('open', { id: c.id }); } }));
    else actions.push(el('span', { class: 'bs-caption', text: c.reason }));
    actions.push(el('span', { class: 'gh-spacer' }));
    if (c.pinned && state.reorder) {
      actions.push(iconButton(0xE5CB, H.format(S('earlier'), c.title), function () { H.send('move', { id: c.id, delta: -1 }); }, c.first));
      actions.push(iconButton(0xE5CC, H.format(S('later'), c.title), function () { H.send('move', { id: c.id, delta: 1 }); }, c.last));
    }
    actions.push(el('button', { class: 'bs-btn bs-btn--text', type: 'button', 'aria-label': H.format(c.pinned ? S('unpin_named') : S('pin_named'), c.title),
      onclick: function () { H.send('pin', { id: c.id }); } },
      [el('span', { class: 'gh-btn-glyph', 'aria-hidden': 'true', text: H.glyph(c.pinned ? 0xE6F9 : 0xF026) }), c.pinned ? S('unpin') : S('pin')]));

    var node = el('article', { class: 'bs-card bs-raised gh-card', 'data-ready': String(ready), 'aria-label': c.title }, [
      el('div', { class: 'gh-card-top' }, [
        el('span', { class: 'gh-glyph', 'aria-hidden': 'true', text: H.glyph(c.glyph) }),
        el('div', { class: 'gh-titles' }, [
          el('h3', { class: 'gh-card-title', text: c.title }),
          c.status ? el('div', { class: 'gh-status', text: c.status }) : null
        ]),
        c.is_new && ready ? el('span', { class: 'bs-tag bs-tag--live', text: S('new') }) : null
      ]),
      el('p', { class: 'bs-body bs-muted gh-flush', text: c.summary }),
      el('p', { class: 'bs-caption gh-flush', text: c.where }),
      el('div', { class: 'gh-actions' }, actions)
    ]);
    if (ready) node.addEventListener('dblclick', function () { H.send('open', { id: c.id }); });
    return node;
  }

  function drawCards() {
    var query = $('search').value;
    var match = H.matcher(query, regexOn);
    var list = $('cards');
    list.replaceChildren();
    // With no search, show the cards of the chosen group in its own order.
    // A search looks through every tool, like the classic view.
    var byId = {};
    state.cards.forEach(function (c) { byId[c.id] = c; });
    var pool = query ? state.cards : (state.order || []).map(function (id) { return byId[id]; }).filter(Boolean);
    var shown = pool.filter(function (c) {
      return match.test([c.title, c.summary, c.where, c.keywords, c.status].join(' '));
    });
    $('found').textContent = query ? H.format(S('found'), shown.length) : '';
    $('found').hidden = !query;
    if (!match.ok) { list.appendChild(el('p', { class: 'gh-empty', text: S('bad_regex') })); return; }
    if (!shown.length) {
      list.appendChild(el('p', { class: 'gh-empty', text: query ? S('none_found') : state.filter === 'pinned' ? S('none_pinned') : S('none_in_group') }));
      return;
    }
    shown.forEach(function (c) { list.appendChild(card(c)); });
  }

  function drawActivity() {
    var rows = $('activity-rows');
    rows.replaceChildren();
    if (!state.activity_on) {
      rows.appendChild(el('p', { class: 'bs-body bs-muted', text: S('activity_off') }));
      rows.appendChild(el('button', { class: 'bs-btn bs-btn--outlined', type: 'button', text: S('turn_on'),
        onclick: function () { H.send('activity-on'); } }));
      return;
    }
    if (!state.activity.length) { rows.appendChild(el('p', { class: 'bs-body bs-muted', text: S('activity_empty') })); return; }
    state.activity.forEach(function (a) {
      rows.appendChild(el('div', { class: 'gh-activity-row', 'data-bad': String(!!a.bad) }, [
        el('span', { class: 'gh-glyph gh-glyph--small', 'aria-hidden': 'true', text: H.glyph(a.glyph) }),
        el('div', {}, [el('div', { class: 'bs-body', text: a.text }), el('div', { class: 'gh-meta', text: a.meta })])
      ]));
    });
  }

  function drawChips() {
    var chips = $('chips');
    chips.replaceChildren();
    state.chips.forEach(function (c) {
      chips.appendChild(el('button', { class: 'bs-chip', type: 'button', 'aria-pressed': String(!!c.on), text: c.label,
        onclick: function () { H.send('filter', { id: c.id }); } }));
    });
  }

  function draw() {
    H.applyTheme(state.theme);
    document.documentElement.lang = S('lang') || 'en';
    $('title').textContent = S('title');
    document.title = S('title');
    $('subtitle').textContent = S('subtitle');
    $('search').placeholder = S('search');
    $('search-label').textContent = S('search');
    $('regex').setAttribute('aria-label', S('regex'));
    $('regex').title = S('regex');
    $('refresh').setAttribute('aria-label', S('refresh'));
    $('refresh').title = S('refresh');
    $('activity-title').textContent = S('activity');
    $('history').textContent = S('history');
    $('version').textContent = S('version');
    $('changelog').textContent = S('changelog');
    $('every').textContent = S('every');
    $('classic').textContent = S('classic');
    drawChips();
    drawCards();
    drawActivity();
    $('page').removeAttribute('aria-busy');
  }

  window.glassReceive = function (next) {
    if (!next || !Array.isArray(next.cards)) return;
    state = next;
    draw();
  };

  $('refresh').querySelector('span').textContent = H.glyph(0xE5D5);
  $('search').addEventListener('input', function () { if (state) drawCards(); });
  $('regex').addEventListener('click', function () {
    regexOn = !regexOn;
    $('regex').setAttribute('aria-pressed', String(regexOn));
    if (state) drawCards();
  });
  $('refresh').addEventListener('click', function () { H.send('refresh'); });
  $('history').addEventListener('click', function () { H.send('history'); });
  $('changelog').addEventListener('click', function () { H.send('changelog'); });
  $('every').addEventListener('click', function () { H.send('every'); });
  $('classic').addEventListener('click', function () { H.send('classic'); });
  document.addEventListener('keydown', function (e) {
    if ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === 'f') { e.preventDefault(); $('search').focus(); }
  });
  H.send('ready');
})();
