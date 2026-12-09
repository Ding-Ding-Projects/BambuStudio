(function (global) {
  'use strict';

  function mount(article, cantonese) {
    const data = global.BambuMelodyCatalog;
    if (!data) return;
    const t = (en, yue) => cantonese ? yue : en;
    const section = document.createElement('section');
    section.className = 'prose-card melody-browser';
    function add(tag, text, parent = section) {
      const el = document.createElement(tag);
      el.textContent = text;
      parent.appendChild(el);
      return el;
    }
    function picker(parent, label) {
      return add('select', '', add('label', label, parent));
    }
    add('h2', t('Listen to a print cue', '試聽打印提示音'));
    add('p', t('Choose a stage or collection to hear its score in this browser. Your printer and print settings stay untouched.',
      '揀一個打印階段或歌曲分類，就可以喺瀏覽器試聽。試聽唔會連接打印機或更改打印設定。'));
    const filters = add('div', '');
    filters.className = 'melody-filters';
    const stage = picker(filters, t('Print stage', '打印階段'));
    stage.add(new Option(t('All stages', '所有階段'), ''));
    data.stages.forEach(s => stage.add(new Option(t(s.name, s.nameYue), s.id)));
    const collection = picker(filters, t('Collection', '歌曲分類'));
    collection.add(new Option(t('All collections', '所有分類'), ''));
    collection.add(new Option(t("Children’s songs", '兒歌'), 'children'));
    const seasons = { classic: '經典', spring: '春季', summer: '夏季', autumn: '秋季', winter: '冬季' };
    for (const name of new Set(data.tunes.map(s => s.season))) {
      collection.add(new Option(t(name[0].toUpperCase() + name.slice(1), seasons[name] || name), name));
    }
    const searchSlot = add('div', '');
    const tune = picker(section, t('Tune', '歌曲'));
    const metadata = add('p', '');
    const actions = add('div', '');
    actions.className = 'melody-actions';
    const listen = add('button', t('Listen', '試聽'), actions);
    const stop = add('button', t('Stop', '停止'), actions);
    for (const b of [listen, stop]) { b.type = 'button'; b.className = 'btn btn-outline'; }
    const status = add('p', '');
    status.setAttribute('role', 'status');
    add('p', t('This preview follows the current source catalog. Check the release notes for the cues included in your installed version.',
      '呢個預覽採用目前原始碼嘅曲目。你所安裝嘅版本有邊啲提示音，可以查閱版本說明。'));
    const downloads = add('a', t('Download a published release', '下載已發佈版本'));
    downloads.href = 'https://github.com/Ding-Ding-Projects/BambuStudio/releases/latest';
    article.querySelector('.docs-body').before(section);

    let audio = null;
    let matched = null;
    let selected = null;
    function halt() {
      const previous = audio;
      audio = null;
      if (previous && previous.state !== 'closed') previous.close().catch(() => {});
      stop.disabled = true;
    }
    function details() {
      halt();
      status.textContent = '';
      selected = data.tunes.find(s => s.id === tune.value);
      listen.disabled = !selected;
      if (!selected) {
        metadata.textContent = t('No tunes match these filters.', '搵唔到符合條件嘅歌曲。');
        return;
      }
      const seconds = selected.notes.reduce((sum, pair) => sum + pair[1], 0) * selected.repeats / 100;
      const owner = data.stages.find(s => s.id === selected.stage);
      metadata.textContent = [t(owner.name, owner.nameYue),
        seconds + t(' seconds', ' 秒'), ...t(selected.aliases, selected.aliasesYue)].join(' · ');
    }
    function filter() {
      const previous = tune.value;
      tune.replaceChildren();
      for (const s of data.tunes) {
        if (stage.value && stage.value !== s.stage) continue;
        if (collection.value === 'children' ? !s.children : collection.value && collection.value !== s.season) continue;
        if (matched && !matched.includes(s.id)) continue;
        tune.add(new Option(t(s.name, s.nameYue), s.id));
      }
      if ([...tune.options].some(o => o.value === previous)) tune.value = previous;
      details();
    }
    const items = data.tunes.map(s => ({id: s.id, text: [s.name, s.nameYue, ...s.aliases, ...s.aliasesYue].join('\n')}));
    const search = global.BambuRegex.createSearchField({labelKey: 'melody.search',
      items: () => items, sampleProvider: () => items.slice(0, 30).map(s => s.text).join('\n'),
      onResults: ids => { matched = ids; filter(); }});
    searchSlot.appendChild(search.element);
    stage.onchange = collection.onchange = filter;
    tune.onchange = details;
    stop.onclick = () => { halt(); status.textContent = t('Stopped.', '已停止。'); };
    listen.onclick = async () => {
      halt();
      const track = selected;
      let ctx;
      try {
        ctx = new (global.AudioContext || global.webkitAudioContext)();
        audio = ctx;
        stop.disabled = false;
        await ctx.resume();
        if (audio !== ctx) return;
        const oscillator = ctx.createOscillator();
        const gain = ctx.createGain();
        oscillator.connect(gain).connect(ctx.destination);
        let time = ctx.currentTime + 0.02;
        gain.gain.value = 0;
        oscillator.start(time);
        const notes = track.repeats === 2 ? track.notes.concat(track.notes) : track.notes;
        for (const [pitch, ticks] of notes) {
          const end = time + ticks / 100;
          const ramp = Math.min(0.006, (end - time) / 3);
          gain.gain.setValueAtTime(0, time);
          if (pitch) {
            oscillator.frequency.setValueAtTime(440 * 2 ** ((pitch - 69) / 12), time);
            gain.gain.linearRampToValueAtTime(0.1, time + ramp);
            gain.gain.setValueAtTime(0.1, end - ramp);
            gain.gain.linearRampToValueAtTime(0, end);
          }
          time = end;
        }
        oscillator.onended = () => {
          if (audio !== ctx) return;
          halt();
          status.textContent = t('Finished playing ', '已播完 ') + t(track.name, track.nameYue);
        };
        oscillator.stop(time);
        status.textContent = t('Playing ', '播放緊 ') + t(track.name, track.nameYue);
      } catch {
        if (ctx && audio !== ctx) return;
        halt();
        status.textContent = t('Audio is unavailable in this browser.', '呢個瀏覽器未能播放聲音。');
      }
    };
    filter();
    const observer = new MutationObserver(() => {
      if (!section.isConnected || section.closest('[hidden]')) halt();
      if (!section.isConnected) { observer.disconnect(); global.removeEventListener('pagehide', halt); }
    });
    observer.observe(document.getElementById('panels'), {childList: true, subtree: true, attributes: true, attributeFilter: ['hidden']});
    global.addEventListener('pagehide', halt);
  }
  global.BambuMelodyBrowser = { mount };
})(window);
