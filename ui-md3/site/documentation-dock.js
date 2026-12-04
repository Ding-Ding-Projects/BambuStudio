(function (global) {
  'use strict';

  function mount(host, pages, definitions, render, select) {
    var site = global.BambuSite;
    var activeApi;
    var container = document.createElement('div');
    container.className = 'documentation-dock dockview-theme-light';
    host.appendChild(container);
    var api = global.BambuDockview.createDockview(container, {
      createComponent: function (options) {
        var page = pages[options.id];
        if (!Object.hasOwn(pages, options.id)) throw new Error('Unknown documentation page');
        page.hidden = false;
        render(options.id);
        return { element: page, init: function () {} };
      }
    });
    function open(id, position) {
      var panel = api.getPanel(id);
      if (!panel) {
        var definition = definitions.find(function (item) { return item.id === id; });
        panel = api.addPanel({ id: id, component: 'page', title: site.text(definition.copy), position: position });
      } else if (position) {
        panel.api.moveTo({ group: position.referencePanel.group, position: position.direction === 'below' ? 'bottom' : position.direction });
      }
      panel.api.setActive();
    }
    var saved = site.get('documentationDock');
    if (saved) {
      try { api.fromJSON(saved); }
      catch (error) { api.clear(); }
    }
    api.onDidActivePanelChange(function (panel) {
      if (activeApi && panel) select(panel.id);
    });
    api.onDidLayoutChange(function () {
      site.set('documentationDock', api.toJSON(), { emit: false });
    });
    function refresh() {
      container.classList.toggle('dockview-theme-dark', site.get('theme') === 'dark');
      api.panels.forEach(function (panel) {
        var definition = definitions.find(function (item) { return item.id === panel.id; });
        panel.api.setTitle(site.text(definition.copy));
      });
    }
    refresh();
    site.subscribe(function (keys) {
      if (keys.includes('theme') || keys.includes('languageMode')) refresh();
    });
    activeApi = true;
    return {
      show: function (id) {
        if (!api.activePanel || api.activePanel.id !== id) open(id);
      },
      split: function (id) {
        var reference = api.activePanel;
        if (reference && reference.id !== id) open(id, {
          referencePanel: reference,
          direction: container.clientWidth < 700 ? 'below' : 'right'
        });
      }
    };
  }
  global.BambuDocumentationDock = { mount: mount };
})(window);
