/*
 * Searchable glass listboxes for every selection box on the site.
 *
 * A native <select> opens the phone's own picker: a long wheel or sheet with no
 * search, in the system's look rather than the site's. Every <select> on the
 * page is kept as the source of truth (its value, its options and its change
 * events stay exactly as the page's own code expects) and is shown as a button
 * that opens a glass panel: the shared search bar from regex.js (plain text, a
 * regex toggle and the regex builder) above a list of the options.
 *
 * - Keyboard: Enter, Space or Alt+Down opens; typing in the search bar filters;
 *   Up, Down, Home and End move through the options; Enter picks; Escape
 *   closes and returns focus to the button.
 * - Screen readers: the button says what it opens and what is chosen; the list
 *   is a listbox, the search input points at the active option.
 * - Phones: the panel is a bottom sheet at narrow widths.
 * - A <select> marked data-native, or one with size or multiple, is left alone.
 *
 * Selects added later (by the melody browser, the settings panel, the
 * calendar) are found by a MutationObserver and enhanced the same way.
 */
(function (global) {
  'use strict';

  var doc = global.document;
  if (!doc) return;
  var site = global.BambuSite;
  var seq = 0;
  var openBox = null;

  function copy(element, key) {
    if (site && site.setCopy) site.setCopy(element, key);
  }

  function optionText(option) {
    return (option.label || option.textContent || '').trim();
  }

  function labelFor(select) {
    if (select.getAttribute('aria-label')) return select.getAttribute('aria-label');
    var label = select.closest('label');
    if (!label && select.id) label = doc.querySelector('label[for="' + select.id + '"]');
    if (!label) return '';
    // The label element wraps the select too; read only its own text.
    var text = '';
    label.childNodes.forEach(function (node) {
      if (node.nodeType === 3) text += node.textContent;
      else if (node !== select && node.nodeType === 1 && !node.classList.contains('lb')) text += node.textContent;
    });
    return text.trim();
  }

  function enhance(select) {
    if (select.__listbox || select.multiple || select.size > 1 || select.hasAttribute('data-native')) return;
    var id = 'lb' + (++seq);
    var box = doc.createElement('div');
    box.className = 'lb';

    var trigger = doc.createElement('button');
    trigger.type = 'button';
    trigger.className = 'lb-trigger';
    trigger.id = id + '-button';
    trigger.setAttribute('aria-haspopup', 'listbox');
    trigger.setAttribute('aria-expanded', 'false');
    trigger.innerHTML = '<span class="lb-value"></span><span class="lb-chevron" data-icon aria-hidden="true">expand_more</span>';
    var valueLine = trigger.querySelector('.lb-value');

    var panel = doc.createElement('div');
    panel.className = 'lb-panel';
    panel.hidden = true;
    var sheetHead = doc.createElement('div');
    sheetHead.className = 'lb-head';
    var title = doc.createElement('p');
    title.className = 'lb-title';
    var close = doc.createElement('button');
    close.type = 'button';
    close.className = 'iconbtn lb-close';
    close.innerHTML = '<span data-icon aria-hidden="true">close</span>';
    close.setAttribute('data-copy-attr', 'aria-label:listbox.close;title:listbox.close');
    sheetHead.appendChild(title);
    sheetHead.appendChild(close);

    var list = doc.createElement('ul');
    list.className = 'lb-list';
    list.id = id + '-list';
    list.setAttribute('role', 'listbox');
    var empty = doc.createElement('p');
    empty.className = 'lb-empty';
    empty.hidden = true;
    copy(empty, 'listbox.empty');

    var visible = null; // ids the search bar let through, or null for all
    var active = -1;    // index into the rendered rows
    var rows = [];

    var search = global.BambuRegex && global.BambuRegex.createSearchField({
      labelKey: 'listbox.search',
      items: function () {
        return Array.prototype.map.call(select.options, function (option, index) {
          return { id: String(index), text: optionText(option) };
        });
      },
      sampleProvider: function () {
        return Array.prototype.map.call(select.options, optionText).join('\n');
      },
      onResults: function (ids) {
        visible = ids ? new Set(ids) : null;
        render(false);
      }
    });
    var input = search ? search.element.querySelector('.sf-input') : null;

    panel.appendChild(sheetHead);
    if (search) panel.appendChild(search.element);
    panel.appendChild(list);
    panel.appendChild(empty);

    function syncValue() {
      var option = select.options[select.selectedIndex];
      valueLine.textContent = option ? optionText(option) : '';
      var name = labelFor(select);
      title.textContent = name;
      trigger.setAttribute('aria-label', (name ? name + ': ' : '') + valueLine.textContent);
      list.setAttribute('aria-label', name || valueLine.textContent);
      trigger.disabled = select.disabled;
      box.classList.toggle('is-disabled', select.disabled);
    }

    function setActive(index, scroll) {
      rows.forEach(function (row, i) { row.classList.toggle('active', i === index); });
      active = index;
      var row = rows[index];
      if (input) {
        if (row) input.setAttribute('aria-activedescendant', row.id);
        else input.removeAttribute('aria-activedescendant');
      }
      if (row && scroll) row.scrollIntoView({ block: 'nearest' });
    }

    function render(keepActive) {
      list.textContent = '';
      rows = [];
      Array.prototype.forEach.call(select.options, function (option, index) {
        if (visible && !visible.has(String(index))) return;
        var row = doc.createElement('li');
        row.id = id + '-o' + index;
        row.className = 'lb-option';
        row.setAttribute('role', 'option');
        row.dataset.index = String(index);
        var chosen = index === select.selectedIndex;
        row.setAttribute('aria-selected', String(chosen));
        if (option.disabled) row.setAttribute('aria-disabled', 'true');
        var check = doc.createElement('span');
        check.className = 'lb-check';
        check.setAttribute('data-icon', '');
        check.setAttribute('aria-hidden', 'true');
        check.textContent = chosen ? 'check' : '';
        var text = doc.createElement('span');
        text.className = 'lb-text';
        text.textContent = optionText(option);
        row.appendChild(check);
        row.appendChild(text);
        row.addEventListener('click', function () { pick(index); });
        list.appendChild(row);
        rows.push(row);
      });
      empty.hidden = rows.length > 0;
      var start = keepActive ? active : rows.findIndex(function (row) { return row.getAttribute('aria-selected') === 'true'; });
      setActive(Math.min(Math.max(start, rows.length ? 0 : -1), rows.length - 1), true);
    }

    function pick(index) {
      var option = select.options[index];
      if (!option || option.disabled) return;
      var changed = select.selectedIndex !== index;
      select.selectedIndex = index;
      syncValue();
      hide(true);
      if (changed) {
        select.dispatchEvent(new Event('input', { bubbles: true }));
        select.dispatchEvent(new Event('change', { bubbles: true }));
      }
    }

    function show() {
      if (select.disabled) return;
      if (openBox && openBox !== api) openBox.hide(false);
      openBox = api;
      visible = null;
      if (input) input.value = '';
      if (search) search.apply();
      panel.hidden = false;
      box.classList.add('open');
      doc.documentElement.classList.toggle('lb-sheet-open', isSheet());
      trigger.setAttribute('aria-expanded', 'true');
      render(false);
      if (input) {
        input.setAttribute('role', 'combobox');
        input.setAttribute('aria-controls', list.id);
        input.setAttribute('aria-expanded', 'true');
        input.focus();
      }
    }

    function hide(returnFocus) {
      if (panel.hidden) return;
      panel.hidden = true;
      box.classList.remove('open');
      doc.documentElement.classList.remove('lb-sheet-open');
      trigger.setAttribute('aria-expanded', 'false');
      if (input) input.setAttribute('aria-expanded', 'false');
      if (openBox === api) openBox = null;
      if (returnFocus) trigger.focus();
    }

    function isSheet() {
      return global.matchMedia && global.matchMedia('(max-width: 599px)').matches;
    }

    function move(step) {
      if (!rows.length) return;
      var next = active;
      for (var tries = 0; tries < rows.length; ++tries) {
        next = (next + step + rows.length) % rows.length;
        if (rows[next].getAttribute('aria-disabled') !== 'true') break;
      }
      setActive(next, true);
    }

    trigger.addEventListener('click', function () { panel.hidden ? show() : hide(true); });
    trigger.addEventListener('keydown', function (event) {
      if (event.key === 'ArrowDown' || event.key === 'ArrowUp') { event.preventDefault(); show(); }
    });
    close.addEventListener('click', function () { hide(true); });
    panel.addEventListener('keydown', function (event) {
      if (event.key === 'Escape') { event.preventDefault(); event.stopPropagation(); hide(true); return; }
      if (event.target !== input) return;
      if (event.key === 'ArrowDown') { event.preventDefault(); move(1); }
      else if (event.key === 'ArrowUp') { event.preventDefault(); move(-1); }
      else if (event.key === 'Home' && rows.length) { event.preventDefault(); setActive(0, true); }
      else if (event.key === 'End' && rows.length) { event.preventDefault(); setActive(rows.length - 1, true); }
      else if (event.key === 'Enter' && rows[active]) { event.preventDefault(); pick(Number(rows[active].dataset.index)); }
    });

    // The page's own code may change the value, the options or disabled without
    // an event; follow all three.
    select.addEventListener('change', function () { syncValue(); if (!panel.hidden) render(true); });
    new MutationObserver(function () { syncValue(); if (!panel.hidden) render(true); })
      .observe(select, { childList: true, subtree: true, characterData: true, attributes: true, attributeFilter: ['disabled', 'aria-label'] });
    ['value', 'selectedIndex'].forEach(function (property) {
      var descriptor = Object.getOwnPropertyDescriptor(HTMLSelectElement.prototype, property);
      if (!descriptor || !descriptor.set) return;
      Object.defineProperty(select, property, {
        configurable: true,
        get: function () { return descriptor.get.call(select); },
        set: function (value) { descriptor.set.call(select, value); syncValue(); }
      });
    });

    var api = { hide: hide, box: box };
    select.__listbox = api;
    select.classList.add('lb-native');
    select.setAttribute('tabindex', '-1');
    select.setAttribute('aria-hidden', 'true');
    select.after(box);
    box.appendChild(trigger);
    box.appendChild(panel);
    if (site && site.applyCopy) site.applyCopy(box);
    syncValue();
  }

  function enhanceAll(root) {
    if (!root || !root.querySelectorAll) return;
    if (root.tagName === 'SELECT') enhance(root);
    root.querySelectorAll('select').forEach(enhance);
  }

  doc.addEventListener('pointerdown', function (event) {
    if (openBox && !openBox.box.contains(event.target)) openBox.hide(false);
  });
  doc.addEventListener('focusin', function (event) {
    if (openBox && !openBox.box.contains(event.target)) openBox.hide(false);
  });

  function start() {
    enhanceAll(doc.body);
    new MutationObserver(function (records) {
      records.forEach(function (record) { record.addedNodes.forEach(enhanceAll); });
    }).observe(doc.body, { childList: true, subtree: true });
  }

  global.BambuListbox = { enhance: enhance, enhanceAll: enhanceAll };
  if (doc.readyState === 'loading') doc.addEventListener('DOMContentLoaded', start);
  else start();
})(typeof window !== 'undefined' ? window : globalThis);
