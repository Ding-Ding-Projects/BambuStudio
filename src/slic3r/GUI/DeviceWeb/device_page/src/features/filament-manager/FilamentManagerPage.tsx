import { useEffect, useState, useMemo, useCallback, useRef, type KeyboardEvent as ReactKeyboardEvent } from 'react';
import { useTranslation } from 'react-i18next';
import useStore from '../../store/AppStore';
import { useFilamentManagerBridge } from './useFilamentManagerBridge';
import { SpoolTable } from './SpoolTable';
import { AddEditDialog } from './AddEditDialog';
import { DetailDialog } from './DetailDialog';
import { ConfirmDialog } from './ConfirmDialog';
import { CloudBadge } from './CloudBadge';
import { CloudHistoryPopover } from './CloudHistoryPopover';
import { ToastStack } from './ToastStack';
import { DebugLogPanel } from './DebugLogPanel';
import { BilingualText } from './BilingualText';
import type { Spool, MachineItem, AmsData } from './types';
import './filament-manager.css';

type TabMode = 'all' | 'ams';
// 列表筛选项（label ↔ 本地字段 ↔ 云端字段）：
//   Brand         brand          filamentVendor
//   Material Type series         filamentName   （完整名，PLA Basic / Support For PA/PET）
type FilterKey = 'brand' | 'series';

const FILTER_LABEL_KEYS: Record<FilterKey, string> = {
  brand: 'Brand', series: 'Material Type',
};
const FILAMENT_TABS: readonly TabMode[] = ['all', 'ams'];

function spoolSearchText(spool: Spool): string {
  return [
    spool.brand,
    spool.material_type,
    spool.series,
    spool.color_name,
    spool.note,
  ]
    .filter((value): value is string => typeof value === 'string' && value.length > 0)
    .join(' ')
    .toLowerCase();
}

export function FilamentManagerPage() {
  const { t } = useTranslation();
  const {
    init, addSpool, batchAddSpool, batchCreateSpools, updateSpool,
    removeSpool, batchRemoveSpool,
    fetchMachines, requestMachinePushall, fetchAmsData,
    fetchPresets,
    fetchCloudSyncStatus, triggerCloudPull, pushAllNow, fetchCloudFilamentConfig,
  } = useFilamentManagerBridge();

  // STUDIO-18110: 进入耗材管理页面时同步刷新所有耗材列表来源——
  // 本地预设（含用户在'准备页 -> 耗材预设'新建的自建耗材）+ 云端 config（标准品牌/类型字典）。
  // 仅 force-refresh 云端不够，自建耗材在前端表现是 presets 字段，需要 fetchPresets 才能拿到。
  const refreshAllFilamentLists = useCallback(async () => {
    await Promise.all([
      fetchPresets(),
      fetchCloudFilamentConfig({ force: true }),
    ]);
  }, [fetchPresets, fetchCloudFilamentConfig]);

  const spools      = useStore((s) => s.filament.spools);
  const presets     = useStore((s) => s.filament.presets);
  const theme       = useStore((s) => s.filament.theme);
  const isLoading   = useStore((s) => s.filament.isLoading);
  const cloudSync   = useStore((s) => s.filament.cloudSync);
  const cloudAutoPushSummary = useStore((s) => s.filament.cloudAutoPushSummary);
  const toasts      = useStore((s) => s.filament.toasts);
  const dismissToast = useStore((s) => s.filament.dismissToast);
  const debugEnabled = useStore((s) => s.filament.debugEnabled);
  const debugLogs    = useStore((s) => s.filament.debugLogs);
  const debugFilter  = useStore((s) => s.filament.debugFilter);
  const setDebugFilter = useStore((s) => s.filament.setDebugFilter);
  const clearDebugLogs = useStore((s) => s.filament.clearDebugLogs);

  // View state
  const [tab, setTab]         = useState<TabMode>('all');
  const [search, setSearch]   = useState('');
  const [filters, setFilters] = useState<Partial<Record<FilterKey, string>>>({});
  const [grouped, setGrouped] = useState(true);
  const [selected, setSelected] = useState<Set<string>>(new Set());
  const canBatchDelete = selected.size > 0;
  const isLoggedIn = cloudSync.logged_in;

  const [filtersExpanded, setFiltersExpanded] = useState(() => {
    try { return localStorage.getItem('bambu.filament.filters.expanded') !== 'false'; }
    catch { return true; }
  });
  const activeFilterLabels = [
    search.trim() && t('Search Filament') + ': ' + search.trim(),
    ...(['brand', 'series'] as const).map(key => filters[key] && t(FILTER_LABEL_KEYS[key]) + ': ' + filters[key])
  ].filter(Boolean);

  // Filter dropdown
  const [openFilter, setOpenFilter] = useState<FilterKey | null>(null);
  const filterTriggerRefs = useRef<Partial<Record<FilterKey, HTMLButtonElement | null>>>({});

  // Cloud sync history popover (triggered by the button next to CloudBadge).
  const [historyOpen, setHistoryOpen] = useState(false);

  // Dialogs
  const [dialogOpen, setDialogOpen]       = useState(false);
  const [editingSpool, setEditingSpool]   = useState<Spool | null>(null);
  const [prefilledSpool, setPrefilledSpool] = useState<Partial<Spool> | null>(null);
  const [detailSpool, setDetailSpool]     = useState<Spool | null>(null);
  const [detailOpen, setDetailOpen]       = useState(false);
  const [sortedSpools, setSortedSpools]   = useState<Spool[]>([]);

  // Custom confirm modal (replaces native `window.confirm()` which leaks the
  // page URL in its title bar when running inside a WebView2 host).
  const [confirmState, setConfirmState] = useState<{
    title: string;
    message?: string;
    confirmText?: string;
    onConfirm: () => void | Promise<unknown>;
  } | null>(null);

  // Internal build: enable debug panel immediately (independent of init() success)
  const setDebugEnabled = useStore((s) => s.filament.setDebugEnabled);
  useEffect(() => {
    const globalFlags = window as Window & { __internalBuild?: boolean };
    if (globalFlags.__internalBuild) {
      setDebugEnabled(true);
    }
  }, [setDebugEnabled]);

    // Init
  useEffect(() => { init(); }, [init]);

  // STUDIO-18110: every time AddEditDialog opens, re-fetch the preset list so
  // that filaments created/deleted on the Prepare page are immediately visible
  // in the brand dropdown. The filament manager pulls data on its own without
  // relying on external modules to push notifications, avoiding coupling.
  useEffect(() => {
    if (dialogOpen) {
      void fetchPresets();
    }
  }, [dialogOpen, fetchPresets]);

  // Kick off cloud status + filament list refresh at mount; if already logged
  // in (e.g. user opened Filament tab after signing in), trigger pull so list
  // matches cloud (C++ also enqueues pull on login — this covers WebView init
  // race / tab opened after pull completed without bridge attached).
  //
  // STUDIO-18110: 刷新 = 本地 presets + 云端 config（见上方 refreshAllFilamentLists 注释）。
  useEffect(() => {
    let cancelled = false;
    void (async () => {
      await fetchCloudSyncStatus();
      if (cancelled) return;
      void refreshAllFilamentLists();
      const { cloudSync: st } = useStore.getState().filament;
      if (st.logged_in) {
        await triggerCloudPull();
      }
    })();
    return () => { cancelled = true; };
  }, [fetchCloudSyncStatus, refreshAllFilamentLists, triggerCloudPull]);

  useEffect(() => {
    if (isLoggedIn) return;
    setSelected(new Set());
    setDetailOpen(false);
    setDetailSpool(null);
    setDialogOpen(false);
    setEditingSpool(null);
    setPrefilledSpool(null);
  }, [isLoggedIn]);

  // Apply theme
  useEffect(() => {
    document.documentElement.dataset.theme = theme;
  }, [theme]);

  // Filter spools
  const filtered = useMemo(() => {
    // Archived spools are hidden in this version (Stats / Archive entries are
    // removed from UX; archive data is still preserved in the store for a
    // future release).
    let list = spools.filter((s) => s.status !== 'archived');

    // Tab filter
    if (tab === 'ams') list = list.filter((s) => s.in_printer === true);

    // Search
    if (search.trim()) {
      const kw = search.trim().toLowerCase();
      list = list.filter((s) => spoolSearchText(s).includes(kw));
    }

    // Filters
    for (const key of Object.keys(filters) as FilterKey[]) {
      const value = filters[key];
      if (value) list = list.filter((s) => s[key] === value);
    }

    return list;
  }, [spools, tab, search, filters]);

  useEffect(() => {
    setSelected((prev) => {
      if (prev.size === 0) return prev;
      const visibleIds = new Set(filtered.map((s) => s.spool_id));
      const next = new Set([...prev].filter((id) => visibleIds.has(id)));
      return next.size === prev.size ? prev : next;
    });
  }, [filtered]);

  // Filter dropdown options
  const getFilterOptions = (key: FilterKey): string[] => {
    const vals = new Set<string>();
    spools.forEach((s) => { const v = s[key]; if (v) vals.add(v); });
    return [...vals].sort();
  };

  // Selection
  const handleToggleSelect = useCallback((id: string) => {
    setSelected((prev) => {
      const next = new Set(prev);
      if (next.has(id)) next.delete(id); else next.add(id);
      return next;
    });
  }, []);

  const handleSelectAll = useCallback(() => {
    setSelected((prev) =>
      prev.size === filtered.length ? new Set() : new Set(filtered.map((s) => s.spool_id))
    );
  }, [filtered]);

  // Actions
  // Delete is uniform across views: confirm -> remove from local store -> cloud DELETE.
  const handleDelete = useCallback((id: string) => {
    setConfirmState({
      title: t('Delete Filament'),
      message: t('Are you sure to permanently delete this filament? This action cannot be undone.'),
      confirmText: t('Delete'),
      onConfirm: () => removeSpool(id),
    });
  }, [removeSpool, t]);

  const handleBatchDelete = useCallback(() => {
    const ids = [...selected];
    if (!ids.length) return;
    setConfirmState({
      title: t('Delete {{count}} Filaments', { count: ids.length }),
      message: t('Are you sure to permanently delete the selected filaments? This action cannot be undone.'),
      confirmText: t('Delete'),
      onConfirm: async () => {
        await batchRemoveSpool(ids);
        setSelected(new Set());
      },
    });
  }, [selected, batchRemoveSpool, t]);

  const handleDetail = useCallback((id: string) => {
    const s = spools.find((x) => x.spool_id === id);
    if (s) { setDetailSpool(s); setDetailOpen(true); }
  }, [spools]);

  const handleAddSimilar = useCallback((id: string) => {
    const s = spools.find((x) => x.spool_id === id);
    if (!s) return;
    setEditingSpool(null);
    setPrefilledSpool({
      brand: s.brand, material_type: s.material_type, series: s.series,
      color_code: s.color_code, color_name: s.color_name,
      initial_weight: s.initial_weight, spool_weight: s.spool_weight,
    });
    setDialogOpen(true);
  }, [spools]);

  const handleEditFromDetail = useCallback((spool: Spool) => {
    setDetailOpen(false);
    setEditingSpool(spool);
    setPrefilledSpool(null);
    setDialogOpen(true);
  }, []);

  const handleOpenAddDialog = useCallback(() => {
    if (!isLoggedIn) return;
    setEditingSpool(null);
    setPrefilledSpool(null);
    setDialogOpen(true);
  }, [isLoggedIn]);

  const handleSubmitAdd = useCallback(async (data: Partial<Spool>, qty: number) => {
    if (qty > 1) return batchAddSpool(data, qty);
    return addSpool(data);
  }, [addSpool, batchAddSpool]);

  const handleSubmitUpdate = useCallback(async (data: Partial<Spool>) => {
    return updateSpool(data);
  }, [updateSpool]);

  // STUDIO-18344: AMS multi-select batch path. Receives the pre-partitioned
  // `creates[]` / `updates[]` from AddEditDialog (already keyed by the
  // tag_uid existence check) and forwards them straight to the bridge.
  const handleBatchCreate = useCallback(async (
    creates: Partial<Spool>[],
    updates: Partial<Spool>[],
  ) => {
    return batchCreateSpools(creates, updates);
  }, [batchCreateSpools]);

  // AMS bridge callbacks for dialog
  const handleFetchMachines = useCallback(async (): Promise<{ machines: MachineItem[]; selectedDevId: string }> => {
    const result = await fetchMachines();
    return result;
  }, [fetchMachines]);

  const handleFetchAmsData = useCallback(async (
    devId?: string,
    switchSelected: boolean = false,
  ): Promise<AmsData | null> => {
    await fetchAmsData(devId, switchSelected);
    return useStore.getState().filament.amsData;
  }, [fetchAmsData]);

  // Cloud is the source of truth: the global sync button is a pure "pull"
  // button. Local mutations are pushed immediately from the C++ side and the
  // dispatcher auto-pulls right after, so the list always reflects the cloud
  // state without the user having to trigger anything.
  const handleCloudSyncClick = useCallback(async () => {
    if (!isLoggedIn) return;
    await Promise.all([
      triggerCloudPull(),
      fetchCloudFilamentConfig({ force: true }),
    ]);
  }, [isLoggedIn, triggerCloudPull, fetchCloudFilamentConfig]);

  // STUDIO-18155：手动"推送本地到云端"按钮的加载态。pushAllNow 入队是同步
  // 操作（C++ 立即把所有 RFID + total>0 spool 入 dispatcher 队列），所以
  // loading 时间通常 < 100 ms，但 dispatcher 串行 PUT 会持续若干秒——这里
  // 仅守住"入队 RPC 往返"这段时间，结果通过 auto_push_summary toast 反馈。
  const [pushingAll, setPushingAll] = useState(false);
  const handlePushAllNowClick = useCallback(async () => {
    if (!isLoggedIn || pushingAll) return;
    setPushingAll(true);
    try {
      await pushAllNow();
    } finally {
      setPushingAll(false);
    }
  }, [isLoggedIn, pushingAll, pushAllNow]);

  // STUDIO-18155：CloudBadge tooltip 显示最近一次 auto-push 摘要。device_state
  // 让用户解释"为啥被节流"（busy=打印中走 10 min cooldown）。
  const autoPushTooltip = useMemo(() => {
    if (!cloudAutoPushSummary) return undefined;
    const s = cloudAutoPushSummary;
    const skipped = s.skipped_cooldown + s.skipped_no_diff + s.skipped_no_rfid;
    return [
      t('Last AMS Auto-Sync'),
      t('Pushed {{n}}, Skipped {{n2}}', { n: s.pushed, n2: skipped }),
      t('Device state: {{state}}', { state: s.device_state }),
    ].join('\n');
  }, [cloudAutoPushSummary, t]);

  return (
    // Font stack: Roboto first to match the native MD3 chrome, HarmonyOS Sans SC
    // retained purely as the CJK fallback (Roboto has no CJK coverage), dead
    // -apple-system dropped from this Windows-only fork. This does NOT close the
    // font gap: nothing in device_page bundles an @font-face, so the webview can
    // only resolve either family through the host process's session-visible
    // AddFontResourceExW registration (Widgets/Label.cpp:275, flags 0 — not
    // FR_PRIVATE), which registers Roboto on Windows and HarmonyOS only under
    // __linux__. Whether the separate WebView2 renderer's DirectWrite collection
    // picks that up is unverified here. The real fix is --font-sans in the
    // styles.css @theme block plus deleting this per-element override; that file
    // is owned elsewhere in this wave.
    <div
      data-testid="filament-page-root"
      data-logged-in={isLoggedIn ? 'true' : 'false'}
      className="flex h-screen overflow-hidden bg-fm-base text-fm-text-primary text-xs leading-[19px] font-['Roboto','HarmonyOS_Sans_SC',system-ui,sans-serif] fm-native-form"
    >
      {/* Main content (sidebar removed: Stats / Archive entries are not
          shipped in this version, and "My Filaments" is the only remaining
          view so a single-item nav is redundant.) */}
      <div className="fm-page-content flex-1 min-h-0 flex flex-col overflow-hidden p-6">
        <div className="flex-1 min-h-0 flex flex-col overflow-hidden gap-4">
          <>
              {/* Toolbar */}
              <div className="fm-toolbar flex flex-wrap items-start justify-between gap-3 shrink-0">
              <div className="fm-toolbar-discovery flex min-w-0 flex-wrap items-center gap-3">
                {/* Tabs */}
                <FilamentTabs tab={tab} isLoggedIn={isLoggedIn} onSelect={setTab} />

                <div className="fm-toolbar-divider w-px h-[16px] bg-fm-border" aria-hidden="true" />

                <button type="button" aria-expanded={filtersExpanded} aria-controls="filament-filter-controls"
                  className="fm-filter-button min-h-9 px-2 focus-visible:outline"
                  onClick={() => {
                    const expanded = !filtersExpanded;
                    setFiltersExpanded(expanded);
                    setOpenFilter(null);
                    try { localStorage.setItem('bambu.filament.filters.expanded', String(expanded)); } catch {}
                  }}>
                  <BilingualText>{t('Search Filament')}</BilingualText>
                  {activeFilterLabels.length > 0 && ' (' + activeFilterLabels.length + ') ' + activeFilterLabels.join(' · ')}
                </button>
                <div id="filament-filter-controls" className={filtersExpanded ? 'flex min-w-0 flex-wrap items-center gap-2' : 'hidden'}>
                {/* Filters */}
                <div className={`fm-filters flex flex-wrap gap-2 ${!isLoggedIn ? 'opacity-40' : ''}`} aria-label={t('Filament List')}>
                  {(['brand', 'series'] as const).map((fk) => (
                    <div key={fk} className="relative min-w-0">
                      <button
                        ref={(node) => { filterTriggerRefs.current[fk] = node; }}
                        type="button"
                        aria-haspopup="listbox"
                        aria-expanded={openFilter === fk}
                        aria-label={`${t(FILTER_LABEL_KEYS[fk])}: ${filters[fk] || t('All')}`}
                        className={`fm-filter-button flex items-center gap-1 px-2 min-h-9 rounded-md cursor-pointer text-sm text-fm-text-primary transition-colors duration-150 hover:bg-fm-hover ${filters[fk] ? 'bg-fm-brand/15 text-fm-brand font-medium' : ''}`}
                        onClick={(event) => {
                          event.stopPropagation();
                          setOpenFilter(openFilter === fk ? null : fk);
                        }}
                        disabled={!isLoggedIn}
                      >
                        <BilingualText>{t(FILTER_LABEL_KEYS[fk])}</BilingualText>
                        <svg className="shrink-0" width="8" height="5" viewBox="0 0 8 5" fill="none" aria-hidden="true">
                          <path d="M1 1l3 3 3-3" stroke="currentColor" strokeWidth="1" />
                        </svg>
                      </button>
                      {openFilter === fk && (
                        <FilterDropdown
                          label={t(FILTER_LABEL_KEYS[fk])}
                          options={getFilterOptions(fk)}
                          current={filters[fk] || ''}
                          onSelect={(val) => {
                            setFilters((prev) => {
                              const next = { ...prev };
                              if (val) next[fk] = val; else delete next[fk];
                              return next;
                            });
                            setOpenFilter(null);
                            window.requestAnimationFrame(() => filterTriggerRefs.current[fk]?.focus());
                          }}
                          onClose={() => {
                            setOpenFilter(null);
                            window.requestAnimationFrame(() => filterTriggerRefs.current[fk]?.focus());
                          }}
                        />
                      )}
                    </div>
                  ))}
                </div>
                <label className={`fm-search flex min-w-[8rem] flex-1 items-center gap-1 bg-fm-inner2 rounded-md px-2 min-h-9 max-w-[200px] ${!isLoggedIn ? 'opacity-40' : ''}`}>
                  <span className="sr-only"><BilingualText>{t('Search Filament')}</BilingualText></span>
                  <svg className="text-fm-text-detail shrink-0" width="14" height="14" viewBox="0 0 14 14" fill="none">
                    <circle cx="6" cy="6" r="4.5" stroke="currentColor" strokeWidth="1.2" />
                    <path d="M9.5 9.5L13 13" stroke="currentColor" strokeWidth="1.2" />
                  </svg>
                  <input
                    data-testid="filament-search"
                    className="bg-transparent border-none outline-none text-fm-text-primary text-xs w-full placeholder:text-fm-text-detail disabled:cursor-not-allowed"
                    type="text"
                    placeholder={t('Search Filament')}
                    value={search}
                    onChange={(e) => setSearch(e.target.value)}
                    disabled={!isLoggedIn}
                  />
                </label>
                </div>
              </div>

              <div className="fm-toolbar-actions flex min-w-0 flex-1 flex-wrap items-center justify-end gap-2">
                {/* Selected state tracks --md-primary through --color-fm-brand.
                    It used to hardcode a neon lime label over a lime tint, which
                    was a third green beside the mint primary in dark theme and
                    measured ~2.1:1 against the light surface. */}
                <button
                  data-testid="filament-group-toggle"
                  data-grouped={grouped ? 'true' : 'false'}
                  type="button"
                  aria-pressed={grouped}
                  className={`fm-action-target inline-flex items-center gap-1 min-h-9 px-3 rounded-lg border-none text-xs transition-colors duration-150 bg-fm-inner text-fm-text-primary border border-fm-border-focus/50 hover:bg-fm-hover ${grouped ? '!bg-fm-brand/10 !border-fm-brand !text-fm-brand' : ''} ${!isLoggedIn ? 'opacity-40 cursor-not-allowed hover:bg-fm-inner' : 'cursor-pointer'}`}
                  onClick={() => setGrouped(!grouped)}
                  disabled={!isLoggedIn}
                >
                  <BilingualText>{t('Group')}</BilingualText>
                </button>
                <CloudBadge
                  state={cloudSync}
                  onPullClick={handleCloudSyncClick}
                  tooltipExtra={autoPushTooltip}
                />
                {/* STUDIO-18155: 手动"推送本地到云端"按钮。和"同步"（pull）
                    分离：pull 是云端→本地，本按钮是本地→云端，绕过 throttle。 */}
                <button
                  type="button"
                  data-testid="filament-push-all"
                  data-pushing={pushingAll ? 'true' : 'false'}
                  className={`fm-icon-target inline-flex items-center justify-center rounded-lg border border-fm-border-focus/50 bg-fm-inner text-fm-text-secondary transition-colors duration-150 ${(!isLoggedIn || pushingAll) ? 'opacity-40 cursor-not-allowed' : 'cursor-pointer hover:bg-fm-hover'}`}
                  title={t('Push Local to Cloud')}
                  aria-label={t('Push Local to Cloud')}
                  onClick={handlePushAllNowClick}
                  disabled={!isLoggedIn || pushingAll}
                >
                  {pushingAll ? (
                    <svg className="animate-spin" width="16" height="16" viewBox="0 0 24 24" fill="none" aria-hidden="true">
                      <circle cx="12" cy="12" r="9" stroke="currentColor" strokeOpacity="0.3" strokeWidth="2"/>
                      <path d="M21 12a9 9 0 0 1-9 9" stroke="currentColor" strokeWidth="2" strokeLinecap="round"/>
                    </svg>
                  ) : (
                    <svg width="18" height="18" viewBox="0 0 18 18" fill="none" aria-hidden="true">
                      <path d="M4.5 13.5h9" stroke="currentColor" strokeWidth="1.2" strokeLinecap="round"/>
                      <path d="M9 4v7" stroke="currentColor" strokeWidth="1.2" strokeLinecap="round"/>
                      <path d="M5.5 7.5L9 4l3.5 3.5" stroke="currentColor" strokeWidth="1.2" strokeLinecap="round" strokeLinejoin="round"/>
                    </svg>
                  )}
                </button>
                <button
                  type="button"
                  className={`fm-icon-target inline-flex items-center justify-center rounded-lg border border-fm-border-focus/50 bg-fm-inner text-fm-text-secondary transition-colors duration-150 ${!isLoggedIn ? 'opacity-40 cursor-not-allowed' : 'cursor-pointer hover:bg-fm-hover'}`}
                  title={t('Sync History')}
                  aria-label={t('Sync History')}
                  onClick={() => setHistoryOpen(true)}
                  disabled={!isLoggedIn}
                >
                  <svg width="18" height="18" viewBox="0 0 18 18" fill="none" aria-hidden="true">
                    <path d="M3.5 9a5.5 5.5 0 1 0 1.6-3.9" stroke="currentColor" strokeWidth="1.2" strokeLinecap="round" strokeLinejoin="round" />
                    <path d="M3.5 4v3h3" stroke="currentColor" strokeWidth="1.2" strokeLinecap="round" strokeLinejoin="round" />
                    <path d="M9 6v3.25L11 10.5" stroke="currentColor" strokeWidth="1.2" strokeLinecap="round" strokeLinejoin="round" />
                  </svg>
                </button>
                {/* MD3 pairs a filled container with its own foreground role.
                    styles.css mirrors --md-primary / --md-error as
                    --color-fm-brand / --color-fm-danger but carries no
                    on-primary / on-error pair, and the literal `text-white` this
                    replaces measured ~1.5:1 over the dark theme's #8bd89b mint —
                    dark being the state the app starts in. Until styles.css
                    (owned elsewhere this wave) gains --color-fm-on-brand /
                    --color-fm-on-danger, use the one existing @theme token that
                    is guaranteed to invert with the theme: fm-base, the page
                    surface. #1b1c21 on #8bd89b is ~10:1 dark; #faf8fd on #146c2e
                    is ~6.2:1 light. Disabled uses the MD3 disabled recipe
                    (on-surface at 12% container, 38% label) instead of a tinted
                    brand fill, which is what made the disabled label worse in
                    dark than the `text-white/70` it replaced. */}
                <button
                  data-testid="filament-add"
                  type="button"
                  className={`fm-action-target inline-flex items-center gap-1 min-h-9 px-3 rounded-lg border-none text-xs transition-colors duration-150 font-medium ${
                    isLoggedIn
                      ? 'cursor-pointer bg-fm-brand text-fm-base hover:bg-fm-brand-hover'
                      : 'cursor-not-allowed bg-fm-text-primary/12 text-fm-text-primary/38'
                  }`}
                  disabled={!isLoggedIn}
                  onClick={handleOpenAddDialog}
                >
                  <BilingualText>{t('Add Filament')}</BilingualText>
                </button>
              </div>
              </div>

              {/* Selection action bar — sole batch-delete entry point for F6.3. */}
              {canBatchDelete && (
                <div className="flex items-center justify-between shrink-0 bg-fm-danger/10 border border-fm-danger/60 rounded-lg px-4 py-2">
                  <div className="flex items-center gap-2 text-fm-danger text-sm">
                    <svg width="16" height="16" viewBox="0 0 16 16" fill="none" className="shrink-0">
                      <circle cx="8" cy="8" r="7" stroke="currentColor" strokeWidth="1.2" fill="none" />
                      <path d="M8 4v5M8 11v.5" stroke="currentColor" strokeWidth="1.4" strokeLinecap="round" />
                    </svg>
                    <BilingualText>{t('Selected {{count}} items', { count: selected.size })}</BilingualText>
                  </div>
                  <div className="flex items-center gap-2">
                    {/* text-fm-base as the on-error stand-in, same reasoning as
                        the Add Filament button above: #1b1c21 on #ffb4ab is
                        ~10:1 dark, #faf8fd on #ba1a1a is ~6.2:1 light. */}
                    <button
                      className="inline-flex items-center gap-[6px] h-[28px] px-3 rounded-md border border-fm-danger bg-fm-danger text-fm-base text-xs cursor-pointer hover:brightness-110"
                      onClick={handleBatchDelete}
                    >
                      <svg width="14" height="14" viewBox="0 0 16 16" fill="none" className="shrink-0">
                        <path d="M4 5h8l-.6 8H4.6L4 5z" stroke="currentColor" strokeWidth="1.1" />
                        <path d="M6 3h4" stroke="currentColor" strokeWidth="1.1" />
                        <path d="M3 5h10" stroke="currentColor" strokeWidth="1.1" />
                        <path d="M6.5 7v4M9.5 7v4" stroke="currentColor" strokeWidth="1" />
                      </svg>
                      <BilingualText>{t('Batch Delete')}</BilingualText>
                    </button>
                    <button
                      className="h-[28px] px-3 rounded-md border border-fm-border-focus/50 bg-transparent text-fm-text-primary text-xs cursor-pointer hover:bg-fm-hover"
                      onClick={() => setSelected(new Set())}
                    >
                      <BilingualText>{t('Clear Selection')}</BilingualText>
                    </button>
                  </div>
                </div>
              )}

              {/* Table */}
              {isLoading ? (
                <div className="flex flex-col items-center justify-center py-20 text-fm-text-detail gap-4"><p><BilingualText>{t('Loading...')}</BilingualText></p></div>
              ) : !isLoggedIn ? (
                <div data-testid="auth-signed-out" className="flex flex-col items-center justify-center py-20 text-center gap-3 rounded-lg border border-fm-border bg-fm-inner">
                  <p className="m-0 text-[15px] leading-[22px] text-fm-text-strong"><BilingualText>{t('Not signed in — no data available')}</BilingualText></p>
                  <p className="m-0 text-xs leading-[19px] text-fm-text-detail"><BilingualText>{t('Please sign in to view your filament library.')}</BilingualText></p>
                </div>
              ) : (
                <SpoolTable
                  spools={filtered}
                  selected={selected}
                  onToggleSelect={handleToggleSelect}
                  onSelectAll={handleSelectAll}
                  grouped={grouped}
                  onDetail={handleDetail}
                  onAddSimilar={handleAddSimilar}
                  onEmptyAdd={handleOpenAddDialog}
                  onDelete={handleDelete}
                  onSortedChange={setSortedSpools}
                />
              )}
          </>
        </div>

        {debugEnabled && (
          <div className="pt-4 mt-auto shrink-0">
            <DebugLogPanel
              logs={debugLogs}
              filter={debugFilter}
              onFilterChange={setDebugFilter}
              onClear={clearDebugLogs}
            />
          </div>
        )}
      </div>

      {/* Dialogs */}
      <AddEditDialog
        open={dialogOpen}
        editingSpool={editingSpool}
        prefilledSpool={prefilledSpool}
        presets={presets.vendors}
        onClose={() => { setDialogOpen(false); setEditingSpool(null); setPrefilledSpool(null); }}
        onSubmitAdd={handleSubmitAdd}
        onSubmitUpdate={handleSubmitUpdate}
        onBatchCreate={handleBatchCreate}
        onFetchMachines={handleFetchMachines}
        onRequestPushall={requestMachinePushall}
        onFetchAmsData={handleFetchAmsData}
      />

      <DetailDialog
        open={detailOpen}
        spool={detailSpool}
        filteredSpools={sortedSpools.length > 0 ? sortedSpools : filtered}
        onClose={() => setDetailOpen(false)}
        onEdit={handleEditFromDetail}
        onNavigate={(id) => {
          const s = spools.find((x) => x.spool_id === id);
          if (s) setDetailSpool(s);
        }}
      />

      <ToastStack toasts={toasts} onDismiss={dismissToast} />

      <CloudHistoryPopover
        open={historyOpen}
        onClose={() => setHistoryOpen(false)}
      />

      <ConfirmDialog
        open={confirmState !== null}
        title={confirmState?.title ?? ''}
        message={confirmState?.message}
        confirmText={confirmState?.confirmText}
        danger
        onCancel={() => setConfirmState(null)}
        onConfirm={async () => {
          const fn = confirmState?.onConfirm;
          setConfirmState(null);
          if (fn) await fn();
        }}
      />
    </div>
  );
}

/* ===== Sub-components ===== */

export function FilamentTabs({ tab, isLoggedIn, onSelect }: {
  tab: TabMode;
  isLoggedIn: boolean;
  onSelect: (tab: TabMode) => void;
}) {
  const { t } = useTranslation();
  return (
    <div className={`fm-tabs flex gap-2 ${!isLoggedIn ? 'opacity-40' : ''}`} role="tablist" aria-label={t('Filament List')}>
      {FILAMENT_TABS.map((tabItem, index) => (
        <button
          type="button"
          role="tab"
          aria-selected={tab === tabItem}
          tabIndex={tab === tabItem ? 0 : -1}
          key={tabItem}
          data-testid={`filament-tab-${tabItem}`}
          data-active={tab === tabItem ? 'true' : 'false'}
          className={`fm-tab px-[10px] py-1 min-h-9 rounded-md cursor-pointer text-xs text-fm-text-secondary flex items-center transition-colors duration-150 hover:bg-fm-hover ${tab === tabItem ? 'bg-fm-input text-fm-text-strong' : ''}`}
          onClick={() => onSelect(tabItem)}
          onKeyDown={(event) => {
            if (!['ArrowLeft', 'ArrowRight', 'ArrowUp', 'ArrowDown'].includes(event.key)) return;
            event.preventDefault();
            const movingForward = event.key === 'ArrowRight' || event.key === 'ArrowDown';
            const nextIndex = movingForward
              ? (index + 1) % FILAMENT_TABS.length
              : (index - 1 + FILAMENT_TABS.length) % FILAMENT_TABS.length;
            onSelect(FILAMENT_TABS[nextIndex]);
            event.currentTarget.parentElement?.querySelectorAll<HTMLButtonElement>('[role="tab"]')[nextIndex]?.focus();
          }}
          disabled={!isLoggedIn}
        >
          <BilingualText>{tabItem === 'all' ? t('All') : t('In Printer')}</BilingualText>
        </button>
      ))}
    </div>
  );
}

export function FilterDropdown({ label, options, current, onSelect, onClose }: {
  label: string; options: string[]; current: string;
  onSelect: (val: string) => void; onClose: () => void;
}) {
  const { t } = useTranslation();
  const values = useMemo(() => ['', ...options], [options]);
  const [activeIndex, setActiveIndex] = useState(() => Math.max(0, values.indexOf(current)));
  const optionRefs = useRef<Array<HTMLButtonElement | null>>([]);
  const onCloseRef = useRef(onClose);

  onCloseRef.current = onClose;

  useEffect(() => {
    const frame = window.requestAnimationFrame(() => optionRefs.current[activeIndex]?.focus());
    const handleDocumentClick = () => onCloseRef.current();
    document.addEventListener('click', handleDocumentClick);
    return () => {
      window.cancelAnimationFrame(frame);
      document.removeEventListener('click', handleDocumentClick);
    };
  }, [activeIndex]);

  const focusOption = (index: number) => {
    setActiveIndex(index);
    optionRefs.current[index]?.focus();
  };

  const handleOptionKeyDown = (event: ReactKeyboardEvent<HTMLButtonElement>, index: number) => {
    if (event.key === 'Escape') {
      event.preventDefault();
      event.stopPropagation();
      onCloseRef.current();
      return;
    }
    if (!['ArrowDown', 'ArrowUp', 'Home', 'End'].includes(event.key)) return;
    event.preventDefault();
    let nextIndex = index;
    if (event.key === 'ArrowDown') nextIndex = (index + 1) % values.length;
    if (event.key === 'ArrowUp') nextIndex = (index - 1 + values.length) % values.length;
    if (event.key === 'Home') nextIndex = 0;
    if (event.key === 'End') nextIndex = values.length - 1;
    focusOption(nextIndex);
  };

  return (
    <div role="listbox" aria-label={label} className="absolute z-[100] bg-fm-sidebar border border-fm-border rounded-lg p-1 min-w-[120px] max-w-[min(18rem,calc(100vw-2rem))] max-h-60 overflow-y-auto shadow-[0_4px_12px_rgba(0,0,0,0.4)]" onClick={(event) => event.stopPropagation()}>
      {values.map((value, index) => {
        const active = current === value;
        return (
          <button
            ref={(node) => { optionRefs.current[index] = node; }}
            type="button"
            role="option"
            aria-selected={active}
            tabIndex={index === activeIndex ? 0 : -1}
            key={value || '__all'}
            className={`fm-filter-option w-full min-h-9 px-3 py-[6px] rounded-sm cursor-pointer text-left text-xs text-fm-text-primary hover:bg-fm-hover ${active ? 'bg-fm-brand/15 text-fm-brand font-medium' : ''}`}
            onClick={() => onSelect(value)}
            onFocus={() => setActiveIndex(index)}
            onKeyDown={(event) => handleOptionKeyDown(event, index)}
          >
            {value ? value : <BilingualText>{t('All')}</BilingualText>}
          </button>
        );
      })}
    </div>
  );
}
