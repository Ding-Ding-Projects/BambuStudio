/*
 * Copy catalog for the GitHub Pages site.
 *
 * Every entry carries English and Hong Kong Cantonese text. Each language holds
 * a tone ladder addressed by that language's own funny level (1 = fully serious,
 * 5 = maximum playfulness); the two ladders are independent, so English can be
 * dead straight while Cantonese is at full volume.
 *
 * Ladder lengths are deliberately allowed to vary and are expanded like this:
 *   5 variants -> levels 1,2,3,4,5 map one to one
 *   3 variants -> levels 1-2 use [0], level 3 uses [1], levels 4-5 use [2]
 *   2 variants -> levels 1-2 use [0], levels 3-5 use [1]
 *   1 variant  -> the same text at every level (proper nouns, legal text, and
 *                 atomic control labels that have no voice to vary)
 *
 * The rule the whole catalog obeys: the funny level changes VOICE, never FACTS.
 * Every warning still names what is unsigned, what is deleted, what is sent, and
 * what the user's options are, at level 5 exactly as at level 1.
 */
(function (global) {
  'use strict';

  var copy = {
    'schedule.heading': { en: ['Scheduled settings'], yue: ['設定時間表'] },
    'schedule.explanation': { en: ['Default: no rules. Local rules temporarily override their selected settings; your base preferences return when the window ends. Higher priority wins; later rules break ties. New rules start disabled.', 'Default: no rules. Local rules borrow the controls for their time window, then hand your base preferences back. Higher priority wins and later rules break ties. New rules start disabled, not on a surprise shift.'], yue: ['預設：冇規則。本機規則於指定時段暫時覆蓋所選設定，結束後回復原有偏好。較高優先次序先，平手由較後規則勝出，新規則預設停用。', '預設：冇規則。本機規則借用控制一段時間，到鐘就交返原有偏好。較高優先次序先，平手由較後規則勝出；新規則先停用，唔會突然返工。'] },
    'schedule.sourcesUnavailable': { en: ['HTTPS API and Home Assistant sources are unavailable: this browser has no paired authenticated privileged mediator or credential-vault access. Local values work without a bridge.', 'HTTPS API and Home Assistant sources have no paired authenticated privileged mediator or credential-vault access in this browser. Those choices stay unavailable instead of pretending to work. Local values need no bridge.'], yue: ['HTTPS API 同 Home Assistant 來源未能使用：此瀏覽器冇配對並驗證身份嘅特權中介或憑證儲存庫存取。本機值唔需要橋接。', '此瀏覽器未有配對並驗證身份嘅特權中介或憑證儲存庫存取，HTTPS API 同 Home Assistant 唔會扮可用，本機值唔需要橋接。'] },
    'schedule.add': { en: ['Add disabled local rule'], yue: ['新增已停用本機規則'] },
    'schedule.import': { en: ['Import scheduled settings JSON'], yue: ['匯入設定時間表 JSON'] },
    'schedule.export': { en: ['Export scheduled settings JSON'], yue: ['匯出設定時間表 JSON'] },
    'schedule.timezone': { en: ['Schedule timezone'], yue: ['時間表時區'] },
    'schedule.timezone.desc': { en: ['Default: the browser’s detected timezone. Windows use local wall time in this named zone. Repeated daylight-saving times match both occurrences; skipped times do not occur. Cross-midnight windows belong to their starting date and weekday.', 'Default: the browser’s detected timezone. The named zone owns the clock. Repeated daylight-saving times match twice; skipped times never appear. Cross-midnight windows keep the starting date and weekday on their paperwork.'], yue: ['預設：瀏覽器偵測嘅時區。時段按此時區嘅本地時間；夏令時間重複時段兩次都符合，跳過時間唔會出現。跨午夜時段屬於開始日期同星期。', '預設：瀏覽器偵測嘅時區。個鐘跟呢個時區；夏令時間重複時段兩次都計，跳過時間冇出現。跨午夜時段嘅文件仍寫開始日期同星期。'] },
    'schedule.search': { en: ['Search this schedule list'], yue: ['搜尋此時間表清單'] },
    'schedule.empty': { en: ['No schedules match. Add a local rule or clear the list filter.', 'No schedules match. Add a local rule or clear the filter; an empty list is not a mystery shift.'], yue: ['冇符合嘅時間表，請新增本機規則或清除篩選。', '冇符合嘅時間表，新增本機規則或清除篩選就可以，空清單唔係神秘更表。'] },
    'schedule.invalid': { en: ['The schedule did not validate or could not be saved. Previous valid settings remain active. Check version 1, timezone, complete non-equal time bounds, dates, weekdays, known local setting values and browser storage.', 'This schedule did not pass validation or storage. Previous valid settings keep their seat. Check version 1, timezone, complete non-equal time bounds, dates, weekdays, known local values and browser storage.'], yue: ['時間表未通過驗證或未能儲存，之前有效設定仍然生效。請檢查第 1 版、時區、完整且唔相同嘅時間界限、日期、星期、本機已知設定值同瀏覽器儲存。', '時間表未過驗證或儲存，之前有效設定仍然保留個位。請檢查第 1 版、時區、完整且唔相同嘅時間界限、日期、星期、本機已知值同瀏覽器儲存。'] },
    'schedule.saved': { en: ['Validated schedules were saved in this browser. Temporary overrides do not rewrite base preferences.', 'Validated schedules are saved in this browser. Temporary overrides borrow the controls, not your base preferences.'], yue: ['已驗證時間表已儲存於此瀏覽器，暫時覆蓋唔會改寫原有偏好。', '已驗證時間表儲存咗喺此瀏覽器，暫時覆蓋只借控制，唔會改寫原有偏好。'] },
    'schedule.label': { en: ['Rule label'], yue: ['規則名稱'] },
    'schedule.enabled': { en: ['Rule enabled'], yue: ['啟用規則'] },
    'schedule.priority': { en: ['Priority, 0 to 999'], yue: ['優先次序，0 至 999'] },
    'schedule.startDate': { en: ['Optional first starting date'], yue: ['可選首個開始日期'] },
    'schedule.endDate': { en: ['Optional last starting date'], yue: ['可選最後開始日期'] },
    'schedule.startTime': { en: ['Start time, inclusive'], yue: ['開始時間，包括此刻'] },
    'schedule.endTime': { en: ['End time, exclusive'], yue: ['結束時間，唔包括此刻'] },
    'schedule.allDay': { en: ['All day'], yue: ['全日'] },
    'schedule.allDay.desc': { en: ['All day is selected, so start and end times are not used. Turn All day off to choose a non-equal time window.', 'All day has the whole clock, so these time fields are not used. Turn it off to choose a non-equal window.'], yue: ['已選全日，唔使用開始及結束時間。關閉全日可選擇唔相同嘅時間時段。', '全日用晒成個鐘，所以呢兩個時間欄唔使用，關閉全日先揀唔相同嘅時間時段。'] },
    'schedule.everyDay': { en: ['Every day'], yue: ['每日'] },
    'schedule.everyDay.desc': { en: ['Every day is selected. Individual weekday controls are unused until you turn it off.', 'Every day already includes every weekday. Turn it off before choosing individual days; no duplicate shifts needed.'], yue: ['已選每日，關閉後先使用個別星期控制。', '每日已經包括晒每個星期，關閉後先揀個別日子，唔使重複排更。'] },
    'schedule.day.0': { en: ['Sunday'], yue: ['星期日'] },
    'schedule.day.1': { en: ['Monday'], yue: ['星期一'] },
    'schedule.day.2': { en: ['Tuesday'], yue: ['星期二'] },
    'schedule.day.3': { en: ['Wednesday'], yue: ['星期三'] },
    'schedule.day.4': { en: ['Thursday'], yue: ['星期四'] },
    'schedule.day.5': { en: ['Friday'], yue: ['星期五'] },
    'schedule.day.6': { en: ['Saturday'], yue: ['星期六'] },
    'schedule.source': { en: ['Rule value source'], yue: ['規則值來源'] },
    'schedule.local': { en: ['Local values'], yue: ['本機值'] },
    'schedule.apiUnavailable': { en: ['HTTPS API unavailable: paired privileged mediator missing'], yue: ['HTTPS API 未能使用：缺少已配對特權中介'] },
    'schedule.homeUnavailable': { en: ['Home Assistant unavailable: paired mediator and vault access missing'], yue: ['Home Assistant 未能使用：缺少已配對中介及憑證儲存庫存取'] },
    'schedule.addValue': { en: ['Add setting to this rule'], yue: ['加入設定到此規則'] },
    'schedule.allValues': { en: ['Every currently supported setting is already included.'], yue: ['已包括全部現時支援嘅設定。'] },
    'schedule.captureStyles': { en: ['Use current base element appearance'], yue: ['使用現時原有元素外觀'] },
    'schedule.remove': { en: ['Remove this rule'], yue: ['移除此規則'] },
    'schedule.remove.desc': { en: ['Remove the local schedule rule named {label}. This does not delete user base preferences.', 'Remove local rule {label}. The rule leaves; your base preferences keep their seats.'], yue: ['移除名為 {label} 嘅本機時間表規則，唔會刪除原有偏好。', '移除本機規則 {label}，規則走，原有偏好繼續坐喺度。'] },
    'schedule.idUnavailable': { en: ['Rule creation requires the browser’s secure random identifier API. Open the page over HTTPS or a supported loopback origin.'], yue: ['新增規則需要瀏覽器嘅安全隨機識別碼 API，請以 HTTPS 或支援嘅本機回環來源開啟網頁。'] },
    'schedule.limit': { en: ['This browser profile supports up to 128 schedule rules. Export or remove a reviewed rule before adding another.', 'The 128-rule safety bound is reached. Export or remove a reviewed rule before giving the roster another seat.'], yue: ['此瀏覽器設定最多支援 128 條時間表規則，請先匯出或移除已檢查規則再新增。', '已到 128 條規則安全界限，先匯出或移除已檢查規則，再畀更表加位。'] },
    'schedule.new': { en: ['New local rule'], yue: ['新本機規則'] },
    'confirm.heading': { en: ['Confirm the exact destructive action'], yue: ['確認確切嘅破壞性操作'] },
    'confirm.explanation': { en: ['Operate both independent keys, then move the slider all the way to 100. Nothing runs before both keys and the full slider are complete. Emergency exit cancels before authorization.', 'Both keys get their own turn, then the slider travels all the way to 100. Until then, nothing runs. Emergency exit cancels before authorization; no half-finished handshake counts.'], yue: ['分別開啟兩個獨立鑰匙，再將滑桿移到 100。兩個鑰匙同完整滑桿未完成之前，唔會執行。緊急離開可於授權前取消。', '兩個鑰匙各自做完，再將滑桿行到 100。未到齊之前唔會執行。緊急離開可於授權前取消，半套握手唔算數。'] },
    'confirm.key1': { en: ['Key 1: the affected data is understood'], yue: ['鑰匙 1：已理解受影響資料'] },
    'confirm.key2': { en: ['Key 2: perform this exact action'], yue: ['鑰匙 2：執行此確切操作'] },
    'confirm.slider': { en: ['Move from 0 to 100 to authorize'], yue: ['由 0 移到 100 先授權'] },
    'confirm.progress': { en: ['Authorization progress'], yue: ['授權進度'] },
    'confirm.locked': { en: ['Slider disabled until both independent keys are operated.', 'The slider is waiting for both independent keys. One key does not get to sign for the other.'], yue: ['兩個獨立鑰匙未完成前，滑桿停用。', '滑桿等緊兩個獨立鑰匙到齊，一個唔可以幫另一個簽名。'] },
    'confirm.ready': { en: ['Both keys are operated. Completing the slider authorizes the named action.', 'Both keys are operated. The full slider now authorizes exactly the named action, no extras.'], yue: ['兩個鑰匙已完成，滑桿行到終點就授權上面列明嘅操作。', '兩個鑰匙到齊，滑桿行到終點就只授權列明嘅操作，唔會加餸。'] },
    'confirm.complete': { en: ['Authorization complete. The named action is now running.', 'Authorization complete. The named action is running; the result still has to earn its success report.'], yue: ['授權完成，現時執行列明嘅操作。', '授權完成，列明嘅操作開始做，結果仲要完成先有得報喜。'] },
    'confirm.failed': { en: ['The action failed. No success is claimed. Close this prompt and use the originating action to review and retry.', 'The action failed, so no success badge gets a seat here. Close this prompt and use the originating action to review and retry.'], yue: ['操作未能完成，唔會聲稱成功。請關閉此提示，再由原有操作檢查同重試。', '操作未能完成，成功牌冇得入座。請關閉此提示，再由原有操作檢查同重試。'] },
    'confirm.exit': { en: ['Emergency exit'], yue: ['緊急離開'] },
    'confirm.search': { en: ['Search confirmation controls'], yue: ['搜尋確認控制'] },
    'confirm.empty': { en: ['No controls match. Clear the filter to see both keys and the slider.', 'No controls match. Clear the filter and the keys and slider will return to work.'], yue: ['冇控制符合搜尋，清除篩選可顯示兩個鑰匙同滑桿。', '冇控制符合搜尋，清除篩選就會請兩個鑰匙同滑桿返工。'] },
    'attention.heading': { en: ['Attention accommodations'], yue: ['專注介面調整'] },
    'attention.focus': { en: ['Focus on the current item'], yue: ['集中睇現時項目'] },
    'attention.focus.desc': { en: ['Default: off. The item you click or focus is emphasized while other items remain visible and usable. Clear focus restores equal emphasis.', 'Default: off. The item you choose gets the spotlight; the others stay where you left them. Clear focus gives everyone equal lighting again.'], yue: ['預設：關閉。突出你按下或聚焦嘅項目，其他項目仍可見同可用。清除焦點後回復一樣顯示。', '預設：關閉。你揀嘅項目企前啲，其他項目仍然原位等你。清除焦點後大家燈光一樣。'] },
    'attention.low': { en: ['Low stimulation'], yue: ['減少刺激'] },
    'attention.low.desc': { en: ['Default: off. Reduce decorative motion and vivid chrome. Informational popups and narration stay in history; warnings and errors remain visible. Platform reduced-motion remains honored.', 'Default: off. Quieter chrome, no decorative motion, and fewer informational interruptions. Warnings and errors still arrive, because quiet does not mean uninformed. Platform reduced-motion still applies.'], yue: ['預設：關閉。減少裝飾動畫同鮮艷介面。一般通知同旁白只留喺歷史，警告同錯誤仍然顯示，並遵從平台減少動畫設定。', '預設：關閉。介面靜啲，裝飾動畫收埋，一般通知少啲打斷。警告同錯誤照講，安靜唔等於唔知情；平台減少動畫仍然有效。'] },
    'attention.time': { en: ['Time awareness'], yue: ['顯示經過時間'] },
    'attention.time.desc': { en: ['Default: off. Show session minutes and minutes since the last change beside the page you are using. This is elapsed time, not a score.', 'Default: off. Session minutes and minutes since a change stay beside the work. The clock reports the number; it does not grade your afternoon.'], yue: ['預設：關閉。喺正在使用嘅網頁旁顯示今次瀏覽分鐘同上次更改後嘅分鐘，唔係評分。', '預設：關閉。瀏覽分鐘同上次更改後嘅分鐘放喺手邊，個鐘只報數，唔會幫你嘅下午評分。'] },
    'attention.one': { en: ['One thing at a time'], yue: ['一次一件事'] },
    'attention.one.desc': { en: ['Default: off. Keep one next action that you choose visible across tab changes and reloads. No action is inferred for you.', 'Default: off. Your chosen next action stays visible after a tab change or reload. The page does not appoint itself your manager.'], yue: ['預設：關閉。保留你揀嘅一個下一步，轉分頁同重新載入後仍然可見，唔會自動幫你推斷。', '預設：關閉。你揀嘅下一步轉分頁同重新載入後仍然喺度，網頁唔會自己升職做你個主管。'] },
    'attention.momentum': { en: ['Momentum reminder'], yue: ['靜置提醒'] },
    'attention.momentum.desc': { en: ['Default: off. After 20 unchanged minutes, offer a dismissible factual reminder. Not now suppresses reminders for 30 minutes. Low stimulation suppresses these reminders.', 'Default: off. After 20 unchanged minutes, the page offers a dismissible reminder, no lecture. Not now buys 30 quiet minutes. Low stimulation also keeps this quiet.'], yue: ['預設：關閉。20 分鐘冇更改後提供可關閉嘅事實提醒。暫時唔需要會暫停提醒 30 分鐘；減少刺激亦會暫停提醒。', '預設：關閉。20 分鐘冇更改後提一句，可以關閉，唔會訓話。暫時唔需要就靜 30 分鐘，減少刺激亦會令提醒靜落嚟。'] },
    'attention.clock.line': { en: ['Session: {session} minutes. Since last change: {unchanged} minutes.', 'Session: {session} minutes. Since last change: {unchanged} minutes. The clock is reporting, not judging.'], yue: ['今次瀏覽：{session} 分鐘。上次更改後：{unchanged} 分鐘。', '今次瀏覽：{session} 分鐘。上次更改後：{unchanged} 分鐘。個鐘只報數，唔評分。'] },
    'attention.action.current': { en: ['Your current next action'], yue: ['你現時嘅下一步'] },
    'attention.action.empty': { en: ['Enter your next action below.', 'What comes next? Jot it down below.'], yue: ['喺下面填低下一步。', '下一步做咩好？喺下面記低先。'] },
    'attention.action.save': { en: ['Save next action'], yue: ['儲存下一步'] },
    'attention.action.saved': { en: ['Next action saved.'], yue: ['已儲存下一步。'] },
    'attention.action.unsaved': { en: ['Could not save the next action to browser storage.'], yue: ['未能將下一步儲存喺瀏覽器。'] },
    'attention.action.edit': { en: ['Edit next action'], yue: ['更改下一步'] },
    'attention.action.desc': { en: ['Default: empty. Enter your own next action, up to 512 characters. It is stored only in this browser.', 'Default: empty. Your own next action, up to 512 characters, stays in this browser. No invented task list will move in.'], yue: ['預設：留空。輸入自己嘅下一步，最多 512 個字元，只儲存於此瀏覽器。', '預設：留空。自己嘅下一步最多 512 個字元，只留喺此瀏覽器，唔會有自作主張嘅任務表搬入嚟。'] },
    'attention.action.invalid': { en: ['Use up to 512 characters without control characters.', 'Up to 512 characters, with control characters left outside. Your previous next action is still in place.'], yue: ['請使用最多 512 個字元，並避免控制字元。', '最多 512 個字元，控制字元留喺門外，之前嘅下一步仍然喺度。'] },
    'attention.focus.clear': { en: ['Clear focus emphasis'], yue: ['清除焦點突出顯示'] },
    'attention.momentum.line': { en: ['Nothing has changed here for {minutes} minutes. You can dismiss this reminder or pause it for 30 minutes.', 'Nothing has changed here for {minutes} minutes. That is the whole report. Dismiss it, or choose 30 quiet minutes.'], yue: ['呢度已經 {minutes} 分鐘冇更改，可以關閉提醒或暫停 30 分鐘。', '呢度已經 {minutes} 分鐘冇更改，報告就係咁多。可以關閉提醒，或者揀 30 分鐘安靜時間。'] },
    'attention.snooze': { en: ['Not now, pause for 30 minutes'], yue: ['暫時唔需要，暫停 30 分鐘'] },
    'attention.snooze.desc': { en: ['Pause momentum reminders for 30 minutes from now. The other accommodations are unchanged.', 'Pause momentum reminders for 30 minutes. The other switches keep their own jobs.'], yue: ['由而家開始暫停靜置提醒 30 分鐘，其他調整保持不變。', '靜置提醒放假 30 分鐘，其他開關繼續做自己嘅工作。'] },
    'settings.emoji': { en: ['Show emojis in dialogs and messages'], yue: ['對話框同訊息顯示表情符號'] },
    'settings.emoji.desc': { en: ['Default: on. Decorative emojis appear beside dialog and message copy. Buttons, labels, accessible names and facts remain unchanged.', 'Default: on. Dialog and message copy gets a decorative emoji. Buttons, labels, accessible names and facts keep their ordinary jobs.'], yue: ['預設：開啟。對話框同訊息文字旁加入裝飾表情符號，按鈕、標籤、無障礙名稱同事實保持不變。', '預設：開啟。對話框同訊息文字旁加個裝飾表情符號，按鈕、標籤、無障礙名稱同事實照做正事。'] },
    'narrator.heading': { en: ['Event narration'], yue: ['事件旁白'] },
    'narrator.enabled': { en: ['Narrate events'], yue: ['讀出事件'] },
    'narrator.enabled.desc': { en: ['Default: off. Speak interface events only after you enable this switch. Nothing is spoken over another line.', 'Default: off. Enable this switch to hear interface events. One line gets the microphone at a time.'], yue: ['預設：關閉。開啟後先會讀出介面事件，每次只讀一段。', '預設：關閉。開啟後先會讀出介面事件，一次一段，唔會爭咪。'] },
    'narrator.pause': { en: ['Pause narration for assistive technology or quiet time'], yue: ['使用輔助技術或安靜時間時暫停旁白'] },
    'narrator.pause.desc': { en: ['Default: off. Pause cancels current and queued speech. Browsers cannot reliably detect an active screen reader; this explicit control keeps narration from competing with it.', 'Default: off. Pause clears the speech queue. Browsers cannot reliably detect a screen reader, so this switch lets the two stop talking over each other.'], yue: ['預設：關閉。暫停會取消現時同等候中嘅旁白。瀏覽器未能可靠偵測屏幕閱讀器，請用此控制避免同時播放。', '預設：關閉。暫停會清空旁白隊列。瀏覽器未能可靠偵測屏幕閱讀器，呢個掣令兩邊唔使爭住講。'] },
    'narrator.language': { en: ['Narrated language'], yue: ['旁白語言'] },
    'narrator.language.desc': { en: ['Default: English. Both reads English followed by Cantonese in a serialized queue.', 'Default: English. Both gives English the first turn, then Cantonese. No duet.'], yue: ['預設：英文。兩者模式先讀英文，再讀廣東話，順序播放。', '預設：英文。兩者模式英文先講，廣東話跟住，唔會合唱。'] },
    'narrator.english': { en: ['English'], yue: ['英文'] },
    'narrator.cantonese': { en: ['Hong Kong Cantonese'], yue: ['香港廣東話'] },
    'narrator.both': { en: ['Both, English then Cantonese'], yue: ['兩者，英文後廣東話'] },
    'narrator.voice.en': { en: ['English voice'], yue: ['英文聲音'] },
    'narrator.voice.yue': { en: ['Cantonese voice'], yue: ['廣東話聲音'] },
    'narrator.voice.desc': { en: ['Default: choose automatically. Only currently installed voices for this language are listed. A chosen voice identity persists if uninstalled; the status states the fallback and any network requirement.', 'Default: choose automatically. This list asks the browser what is installed, rather than imagining a voice into existence. Your choice stays saved if it goes missing; the status names the fallback and network requirement.'], yue: ['預設：自動選擇。只列出此語言已安裝嘅聲音。已選聲音移除後會保留選擇，並列明替代聲音同網絡需要。', '預設：自動選擇。聲音清單向瀏覽器查證，唔會憑空作出嚟。移除聲音後仍保留選擇，並列明替代聲音同網絡需要。'] },
    'narrator.auto': { en: ['Choose automatically'], yue: ['自動選擇'] },
    'narrator.notInstalled': { en: ['Selected voice is not installed'], yue: ['所選聲音尚未安裝'] },
    'narrator.unavailable': { en: ['Speech synthesis is unavailable in this browser.', 'This browser has no speech synthesis to hand over. The page stays usable without narration.'], yue: ['此瀏覽器未能提供語音合成。', '此瀏覽器冇語音合成交出嚟，冇旁白都照樣可以用網頁。'] },
    'narrator.noVoice': { en: ['No installed voice can read this language. Other language tracks remain available.', 'No installed voice reads this language yet. Other installed language tracks can still take their turn.'], yue: ['未有已安裝聲音可讀出此語言，其他語言仍可使用。', '暫時冇已安裝聲音識讀此語言，其他已安裝語言仍然可以輪住講。'] },
    'narrator.fallback': { en: ['Selected voice is not installed. Currently using {name}; your saved choice is retained.', 'The selected voice is not installed. {name} takes this turn; your saved choice keeps its place.'], yue: ['所選聲音尚未安裝，現時使用 {name}；已儲存嘅選擇保持不變。', '所選聲音未安裝，今次由 {name} 頂上，已儲存嘅選擇仍然保留個位。'] },
    'narrator.fallbackNetwork': { en: ['Selected voice is not installed. Currently using {name}; your saved choice is retained. This fallback needs a network connection, and its platform service handles spoken text.', 'The selected voice is not installed. {name} takes this turn while your choice stays saved. This fallback needs the network, and the platform service handles its spoken text.'], yue: ['所選聲音尚未安裝，現時使用 {name}；已儲存嘅選擇保持不變。此替代聲音需要網絡，旁白文字由平台服務處理。', '所選聲音未安裝，今次由 {name} 頂上，原選擇仍然保留。此替代聲音需要網絡，平台服務處理旁白文字。'] },
    'narrator.activeLocal': { en: ['Currently using local voice: {name}.', 'Local voice {name} has this turn.'], yue: ['現時使用本機聲音：{name}。', '今次支咪交畀本機聲音 {name}。'] },
    'narrator.activeNetwork': { en: ['Currently using {name}. This voice needs a network connection and may be unavailable offline. Spoken text is handled by the platform voice service.', '{name} has this turn and needs the network; offline it may go quiet. The platform voice service handles the spoken text.'], yue: ['現時使用 {name}。此聲音需要網絡，離線時可能未能使用；旁白文字由平台聲音服務處理。', '今次由 {name} 講，需要網絡，離線可能靜落嚟；平台聲音服務處理旁白文字。'] },
    'narrator.rate': { en: ['Speech rate'], yue: ['說話速度'] },
    'narrator.rate.desc': { en: ['Default: 1, normal delivery. Browser range: 0.1 to 10.', 'Default: 1, normal delivery. The browser accepts 0.1 to 10; the slider does not change the facts being read.'], yue: ['預設：1，正常速度。瀏覽器範圍：0.1 至 10。', '預設：1，正常速度。瀏覽器接受 0.1 至 10，速度改咗，事實唔會跟住改。'] },
    'narrator.pitch': { en: ['Speech pitch'], yue: ['說話音高'] },
    'narrator.pitch.desc': { en: ['Default: 1, normal delivery. Browser range: 0 to 2.', 'Default: 1, normal delivery. The browser accepts 0 to 2; no surprise opera is required.'], yue: ['預設：1，正常音高。瀏覽器範圍：0 至 2。', '預設：1，正常音高。瀏覽器接受 0 至 2，唔使突然唱大戲。'] },
    'narrator.preview': { en: ['Preview selected voices'], yue: ['試聽所選聲音'] },
    'narrator.preview.desc': { en: ['Preview uses the saved language and voice choices. Enable narration and turn pause off first.', 'Preview uses your saved language and voice choices. Enable narration and turn pause off first; the switch is still in charge.'], yue: ['試聽會使用已儲存嘅語言同聲音。請先開啟旁白並關閉暫停。', '試聽會使用已儲存嘅語言同聲音。請先開啟旁白並關閉暫停，個掣仍然作主。'] },
    'narrator.preview.line': { en: ['This is the selected event narration voice.', 'This is the selected event narration voice. The microphone is working.'], yue: ['呢個係所選嘅事件旁白聲音。', '呢個係所選嘅事件旁白聲音，支咪正常運作。'] },
    'narrator.stop': { en: ['Stop queued speech'], yue: ['停止等候中旁白'] },
    'wording.heading': { en: ['Personal wording'], yue: ['個人用字'] },
    'wording.upload': { en: ['Load local wording JSON'], yue: ['載入本機用字 JSON'] },
    'wording.replace': { en: ['Replace local wording JSON'], yue: ['更換本機用字 JSON'] },
    'wording.clear': { en: ['Clear personal wording'], yue: ['清除個人用字'] },
    'wording.explanation': { en: ['Default: no file. A validated file changes only shipped interface wording in this browser. It is never uploaded, exported, or added to history. URLs, code, release records and entered values stay exact. Clear restores the original wording.', 'Default: no file. Your validated wording stays in this browser, never in uploads, exports or history. URLs, code, release records and entered values keep their own shoes on. Clear restores the original wording.'], yue: ['預設：未載入檔案。驗證後只更改此瀏覽器嘅介面用字，唔會上傳、匯出或加入歷史。網址、程式碼、發行記錄同輸入值保持原樣；清除後即時還原。', '預設：未載入檔案。驗證後嘅個人用字只留喺此瀏覽器，唔會上傳、匯出或加入歷史。網址、程式碼、發行記錄同輸入值照舊行路；清除後即時還原。'] },
    'wording.empty': { en: ['No wording file loaded; original wording is active.', 'No wording file loaded. The original wording still has the microphone.'], yue: ['未載入用字檔案，現時使用原有用字。', '未載入用字檔案，原有用字仲揸住支咪。'] },
    'wording.loaded': { en: ['Validated wording is active and saved privately in this browser.', 'Validated wording is active, with its private saved copy staying in this browser. No travel plans.'], yue: ['已驗證嘅用字已套用，並儲存於此瀏覽器嘅私人資料。', '已驗證嘅用字已套用，私人儲存只留喺此瀏覽器，冇出街行程。'] },
    'wording.session': { en: ['Validated wording is active for this visit; browser storage is unavailable.', 'Validated wording works for this visit. Browser storage is unavailable, so it has not earned a saved-state claim.'], yue: ['已驗證嘅用字只於今次瀏覽生效；瀏覽器儲存未能使用。', '已驗證嘅用字今次用到，瀏覽器儲存未能使用，唔會扮已經儲存咗。'] },
    'wording.invalid': { en: ['File rejected: use schema version 1, unique string entries, and the documented size limits. The previous valid wording remains active.', 'This file did not pass inspection. Use schema version 1, unique string entries and the documented size limits. The previous valid wording keeps its seat.'], yue: ['檔案未獲接受：請使用第 1 版格式、唯一字串項目同文件列明嘅大小限制。之前有效嘅用字仍然生效。', '呢個檔案未過檢查，請用第 1 版格式、唯一字串項目同文件列明嘅大小限制。之前有效嘅用字仍然保留個位。'] },
    'wording.clearFailed': { en: ['Browser storage could not be cleared. Clear this page’s site data in browser settings to reset the wording.', 'Browser storage would not clear, so no reset success is being announced. Clear this page’s site data in browser settings to reset the wording.'], yue: ['未能清除瀏覽器儲存。請喺瀏覽器設定清除此網頁嘅資料，以重設用字。', '瀏覽器儲存清唔到，唔會扮重設成功。請喺瀏覽器設定清除此網頁嘅資料，以重設用字。'] },
    'automation.heading': { en: ['MCP and CLI automation'], yue: ['MCP 及 CLI 自動化'] },
    'automation.body': {
      en: [
        'In development: stdio and authenticated HTTP tools for projects, headless slicing, and configured printers. Physical-printer acceptance is tracked separately.',
        'Automation is still in development: stdio and authenticated HTTP tools for projects, headless slicing, and configured printers. The physical printers keep their own acceptance queue, tracked separately.',
        'Still on the workbench: stdio and authenticated HTTP tools for projects, headless slicing, and configured printers. Physical printers do not take the computer’s word for it: their acceptance is tracked separately.'
      ],
      yue: [
        '開發中：透過 stdio 及已驗證身份的 HTTP 工具操作專案、背景切片及已設定的打印機。真機驗收另外記錄。',
        '自動化仲喺開發中：stdio 同已驗證身份嘅 HTTP 工具用嚟處理專案、背景切片同已設定嘅打印機。真機驗收有自己條隊，另外記錄。',
        '仲喺工作枱上：stdio 同已驗證身份嘅 HTTP 工具用嚟處理專案、背景切片同已設定嘅打印機。真機唔會聽電腦講兩句就當過關，驗收要另外記錄。'
      ]
    },
    'automation.guide': { en: ['Read setup and verification status'], yue: ['閱讀設定方法及驗證狀態'] },
    /* ---------------------------------------------------------------- shell */
    'shell.brand': { en: ['Bambu Studio'], yue: ['Bambu Studio'] },
    'shell.tagline': { en: ['Material Design 3'], yue: ['Material Design 3'] },
    'shell.skip': { en: ['Skip to content'], yue: ['跳去內容'] },
    'shell.launch': {
      en: ['Launch app', 'Launch the app', 'Launch it'],
      yue: ['開啟應用', '開個 App 嚟玩', '撳落去玩啦']
    },
    'shell.theme.toggle': {
      en: ['Toggle light / dark'],
      yue: ['切換淺色 / 深色']
    },
    'shell.language': { en: ['Language mode'], yue: ['語言模式'] },
    'shell.notifications': {
      en: ['Notifications'],
      yue: ['通知']
    },
    'shell.notifications.empty': {
      en: [
        'No notifications yet.',
        'Nothing has happened worth telling you about yet.',
        'Empty. Go press something and I will start gossiping.'
      ],
      yue: [
        '暫時未有通知。',
        '未有嘢值得通知你。',
        '一片空白。你撳多幾嘢，我就有得八卦。'
      ]
    },
    'shell.notifications.clear': { en: ['Clear all'], yue: ['清除全部'] },
    'shell.notifications.dismiss': { en: ['Dismiss this notification'], yue: ['關閉呢個通知'] },
    'shell.tabsearch': {
      en: ['Search tabs', 'Find a tab', 'Where did that tab go?'],
      yue: ['搜尋分頁', '搵分頁', '嗰個分頁去咗邊？']
    },
    'shell.overflow': {
      en: ['More tabs', 'More tabs', 'The tabs that would not fit']
    ,
      yue: ['更多分頁', '仲有分頁', '塞唔落嘅分頁喺呢度']
    },
    'shell.tabmenu': { en: ['Tab actions'], yue: ['分頁操作'] },
    'shell.pin': { en: ['Pin tab'], yue: ['釘住分頁'] },
    'shell.unpin': { en: ['Unpin tab'], yue: ['解除釘住'] },
    'shell.splitDoc': { en: ['Open beside current page'], yue: ['喺目前頁面旁邊開啟'] },
    'shell.moveleft': { en: ['Move left'], yue: ['向左移'] },
    'shell.moveright': { en: ['Move right'], yue: ['向右移'] },
    'shell.resettabs': { en: ['Reset tab order'], yue: ['還原分頁次序'] },
    'shell.group': { en: ['Group'], yue: ['分組'] },
    'shell.sections': { en: ['Site sections'], yue: ['網站分區'] },

    /* --------------------------------------------------------------- tabs */
    'tab.overview': { en: ['Overview'], yue: ['總覽'] },
    'tab.screens': { en: ['Screens'], yue: ['介面'] },
    'tab.materialyou': { en: ['Material You'], yue: ['Material You'] },
    'tab.download': { en: ['Download'], yue: ['下載'] },
    'tab.changelog': { en: ['Changelog'], yue: ['更新日誌'] },
    'tab.regex': { en: ['Regex lab'], yue: ['正則實驗室'] },
    'tab.build': { en: ['How it is built'], yue: ['點樣砌出嚟'] },
    'tab.settings': { en: ['Settings'], yue: ['設定'] },

    'group.product': { en: ['Product'], yue: ['產品'] },
    'group.tools': { en: ['Tools'], yue: ['工具'] },
    'group.project': { en: ['Project'], yue: ['專案'] },

    /* ------------------------------------------------------------ overview */
    'overview.eyebrow': {
      en: [
        'Independent concept redesign',
        'Independent concept redesign',
        'An unofficial redesign, done properly',
        'Nobody asked for this redesign. We did it anyway.',
        'Nobody asked for this redesign. We did it anyway, and it looks great.'
      ],
      yue: [
        '獨立概念重新設計',
        '獨立概念重新設計',
        '非官方重新設計，但做得認真',
        '無人叫我哋改，我哋照改。',
        '無人叫我哋改，我哋照改，仲要改到靚仔。'
      ]
    },
    'hero.headline': {
      en: [
        'Bambu Studio, rebuilt on Material Design 3.',
        'Bambu Studio, rebuilt on Material Design 3 — every screen.',
        'Bambu Studio, wearing Material You.',
        'Bambu Studio went for a Material You makeover and kept the receipts.',
        'Bambu Studio walked into a Material You salon and walked out with cheekbones.'
      ],
      yue: [
        'Bambu Studio 全面改用 Material Design 3。',
        'Bambu Studio 成個介面轉晒 Material Design 3。',
        'Bambu Studio 換咗 Material You 新衫。',
        'Bambu Studio 去咗做 Material You facial，靚咗好多。',
        'Bambu Studio 入咗 Material You 髮型屋，出返嚟連骨相都靚埋。'
      ]
    },
    'hero.lede': {
      en: [
        'A Material Design 3 restyle of the Bambu Studio slicer. It runs entirely in the browser: light and dark themes, a density toggle, and an accent seed colour that regenerates the whole tonal palette.',
        'A Material Design 3 restyle of the Bambu Studio slicer — every screen, faithfully rebuilt. Runs entirely in the browser: light and dark, a density toggle, and an accent seed colour that regenerates the whole tonal palette.',
        'Every screen of the Bambu Studio slicer, restyled in Material Design 3 and running in your browser. Flip the theme, squeeze the density, pick a seed colour and watch the entire palette follow along.',
        'We took every screen of the slicer, put it through Material Design 3, and left it running in your browser. Flip light to dark, squeeze the density, throw a seed colour at it and the whole palette obediently regenerates.',
        'Every single screen of the slicer got the Material Design 3 treatment, and it all runs in your browser with no install. Flip light to dark, squash the density, lob a seed colour at it and the entire palette rearranges itself like it was waiting to be asked.'
      ],
      yue: [
        'Bambu Studio 切片軟件嘅 Material Design 3 改造版，完全喺瀏覽器行：淺色深色、密度切換，仲有種子色一改就重新生成成套色階。',
        'Bambu Studio 切片軟件嘅 Material Design 3 改造版，每一版都照住重砌，完全喺瀏覽器行：淺色深色、密度切換，種子色一改就重新生成成套色階。',
        '成個切片軟件嘅介面都用 Material Design 3 重新設計，喺瀏覽器就行得。轉主題、收密度、揀隻種子色，成套色階即刻跟住變。',
        '我哋將每一版介面掉入 Material Design 3 度洗一次，然後放喺瀏覽器等你玩。淺轉深、密度收窄、掟隻種子色入去，成套色階乖乖哋自己重生。',
        '每一版介面都做過 Material Design 3 大改造，喺瀏覽器直接行，唔使裝。淺轉深、密度收到貼晒、隨手掟隻種子色入去，成套色階即刻自動執位，好似等咗你好耐咁。'
      ]
    },
    'hero.cta.launch': {
      en: ['Launch the app', 'Launch the app', 'Open the prototype', 'Go press things', 'Go press things, nothing breaks'],
      yue: ['開啟應用', '開啟應用', '開個原型嚟睇', '入去撳嘢啦', '入去亂撳都唔會爆']
    },
    'hero.cta.download': {
      en: ['Download for Windows', 'Download the Windows app', 'Get the real Windows build'],
      yue: ['下載 Windows 版', '下載 Windows 應用', '攞真身 Windows 版']
    },
    'hero.cta.source': {
      en: ['View source', 'View source', 'Read the code'],
      yue: ['查看原始碼', '查看原始碼', '睇下啲 code']
    },
    'hero.integrity': {
      en: [
        'The Windows build is unsigned and installs per user. A SHA-256 checksum file is published beside it. The checksum confirms the file arrived intact; it does not confirm who published it.',
        'The Windows build is unsigned and installs per user. A SHA-256 checksum file ships beside it. The checksum proves the file arrived intact — it proves nothing about who published it.',
        'Heads up: the Windows build is unsigned and installs per user. The SHA-256 file beside it proves the download arrived intact — it does not prove who made it. Windows will say so too.',
        'Fair warning: this Windows build is unsigned and installs per user, just for you. The SHA-256 file proves the bytes arrived unharmed, not that anyone trustworthy made them. Windows SmartScreen will have opinions.',
        'Fair warning: this Windows build is unsigned and installs per user only. The SHA-256 file proves the bytes survived the trip — it proves absolutely nothing about who packed them. SmartScreen will squint at you, and honestly it has a point.'
      ],
      yue: [
        'Windows 版未簽名，以每位使用者身分安裝，旁邊有 SHA-256 檢查碼檔案。檢查碼只證明檔案完整，唔證明係邊個發佈。',
        'Windows 版未簽名，以每位使用者身分安裝，旁邊附有 SHA-256 檢查碼。檢查碼證明檔案完整，但唔會證明發佈者身分。',
        '講明先：Windows 版未簽名，淨係裝俾你自己。旁邊嘅 SHA-256 只證明檔案冇壞，唔證明係邊個整。Windows 都會咁話你知。',
        '醜話講前頭：呢個 Windows 版未簽名，淨係裝俾你一個人。SHA-256 只證明啲 byte 冇喺路上跌親，唔代表整佢嗰個係好人。SmartScreen 一定有意見。',
        '醜話講前頭：呢個 Windows 版未簽名，淨係裝俾你一個。SHA-256 只證明啲 byte 一路平安到埗，完全唔證明係邊個包嘅。SmartScreen 一定側埋眼望你，講真佢都唔算冤枉你。'
      ]
    },
    'hero.checksum': { en: ['SHA-256 file'], yue: ['SHA-256 檔案'] },
    'hero.releaseDetails': { en: ['Release details'], yue: ['發佈詳情'] },
    'hero.chip.layers': { en: ['Sliced · 180 layers'], yue: ['已切片 · 180 層'] },
    'hero.chip.accent': { en: ['Accent → tonal ramp'], yue: ['種子色 → 色階'] },
    'hero.chip.time': { en: ['1h 24m · 23.4 g'], yue: ['1 小時 24 分 · 23.4 克'] },
    'hero.art.alt': {
      en: ['A desktop 3D printer creating a faceted model while luminous sliced toolpaths surround the build plate.'],
      yue: ['一部枱面 3D 打印機正喺度打印一個多面體模型，發光嘅切片路徑圍住打印板。']
    },
    'overview.facts.heading': {
      en: [
        'What this site actually is',
        'What this site actually is',
        'What you are looking at',
        'What you are actually looking at',
        'What you have wandered into'
      ],
      yue: [
        '呢個網站究竟係乜',
        '呢個網站究竟係乜',
        '你而家睇緊咩',
        '你而家究竟睇緊咩',
        '你行咗入嚟嘅係咩地方'
      ]
    },
    'overview.facts.body': {
      en: [
        'This page is a static site with no build step, trackers or CDN. Fonts, interface artwork and code are served from this repository. On an eligible repeat visit, the dim sum card loads one public catalog release photo without a referrer. Preferences stay in your browser.',
        'This page is static: no build step, trackers or CDN. Fonts, interface artwork and code come from this repository. An eligible dim sum surprise loads one public catalog release photo without a referrer, and your preferences never leave your browser.',
        'No build step, no trackers, no CDN. Fonts, interface artwork and every line of script come from this repository; an eligible dim sum visit fetches one public catalog release photo without a referrer. Your preferences stay in your browser.',
        'No build step, no trackers, no CDN, no cookie banner to decline. Fonts, interface artwork and script come from this repository; the occasional dim sum card fetches one public catalog release photo without a referrer. Preferences never leave your browser.',
        'No build step, trackers, CDN, or cookie banner for you to angrily decline. Fonts, interface artwork and every line of script come from this repository; when the dim sum trolley visits, it fetches one public catalog release photo without bringing a referrer. Your preferences stay locked in your browser like a diary.'
      ],
      yue: [
        '呢一版係靜態網站，冇建置步驟、追蹤器或 CDN。字型、介面圖像同程式碼全部由呢個 repository 提供；合資格嘅再次到訪抽中點心時，只會唔帶 referrer 載入一張公開 catalog release 相。偏好只存喺你部瀏覽器。',
        '呢一版係靜態網站：冇建置步驟、追蹤器或 CDN。字型、介面圖像同程式碼全部由呢個 repository 出；點心驚喜抽中時只會唔帶 referrer 載入一張公開 catalog release 相，偏好唔會離開你部瀏覽器。',
        '冇建置步驟、冇追蹤、冇 CDN。字型、介面圖像同每一行 script 都由呢個 repository 出；點心抽中時只會唔帶 referrer 攞一張公開 catalog release 相。偏好安安穩穩留喺你部瀏覽器。',
        '冇建置步驟、冇追蹤、冇 CDN，連俾你撳拒絕嘅 cookie 橫額都冇。字型、介面圖像同 script 全部自己 repository 出；偶爾點心卡只會唔帶 referrer 攞一張公開 catalog release 相。偏好唔會離開你部瀏覽器。',
        '冇建置步驟、追蹤器、CDN，連俾你嬲住撳拒絕嘅 cookie 橫額都慳返。字型、介面圖像同每一行 script 都係自己 repository 出；點心車到站先唔帶 referrer 攞一張公開 catalog release 相。偏好就好似日記咁鎖喺你部瀏覽器。'
      ]
    },
    'overview.stat.releases': { en: ['Published releases'], yue: ['已發佈版本'] },
    'overview.stat.screens': { en: ['Restyled screens'], yue: ['重新設計嘅介面'] },
    'overview.stat.cases': { en: ['Layout cases checked'], yue: ['已檢查嘅版面情況'] },
    'overview.stat.trackers': { en: ['Trackers'], yue: ['追蹤器'] },

    /* ------------------------------------------------------------- screens */
    'screens.heading': {
      en: [
        'Screens',
        'Screens',
        'Every screen, restyled',
        'Every screen, restyled — yes, even the boring ones',
        'Every screen, restyled — yes, even the ones nobody screenshots'
      ],
      yue: [
        '介面',
        '介面',
        '每一版都重新設計',
        '每一版都重新設計 — 連悶嗰啲都有份',
        '每一版都重新設計 — 連冇人截圖嗰啲都執埋'
      ]
    },
    'screens.body': {
      en: [
        'The real Bambu Studio tab set, plus the connected-home handover this fork adds. Each card links to the matching screen in the interactive prototype.',
        'The real Bambu Studio tab set, plus the connected-home handover this fork adds. Each card opens the matching screen in the interactive prototype.',
        'The genuine Bambu Studio tab set, plus the Home Assistant handover this fork adds on top. Tap a card and the prototype opens on that screen.'
      ],
      yue: [
        '真實 Bambu Studio 嘅分頁組合，加埋呢個分支新增嘅智能家居交接。每張卡片對應原型入面同一版介面。',
        '真實 Bambu Studio 嘅分頁組合，加埋呢個分支新增嘅智能家居交接。撳張卡就會開返原型嗰一版。',
        '正牌 Bambu Studio 嘅分頁組合，再加呢個分支自己加嘅 Home Assistant 交接。撳張卡，原型即刻跳去嗰一版。'
      ]
    },

    'screen.home': { en: ['Home'], yue: ['主頁'] },
    'screen.home.body': {
      en: [
        'Start a project, reopen recent work, and browse the model library.',
        'Start a project, reopen recent work, browse the model library.',
        'Start something, reopen the thing you abandoned last night, or go shopping in the model library.'
      ],
      yue: [
        '開新專案、重開最近嘅工作、瀏覽模型庫。',
        '開新專案、重開最近嘅工作、行下模型庫。',
        '開新嘢、重開你尋晚放棄咗嗰件、或者入模型庫行下街。'
      ]
    },
    'screen.prepare': { en: ['Prepare'], yue: ['準備'] },
    'screen.prepare.body': {
      en: [
        'The 3D editor: gizmo rail, scene tools, and the printer and process sidebar.',
        'The 3D editor — gizmo rail, scene tools, printer and process sidebar.',
        'The 3D editor, where the gizmo rail, the scene tools and the printer sidebar all fight for your attention.'
      ],
      yue: [
        '3D 編輯器：工具導軌、場景工具、打印機同流程側欄。',
        '3D 編輯器 — 工具導軌、場景工具、打印機同流程側欄。',
        '3D 編輯器，工具導軌、場景工具同打印機側欄喺度爭住要你注意佢。'
      ]
    },
    'screen.preview': { en: ['Preview'], yue: ['預覽'] },
    'screen.preview.body': {
      en: [
        'The G-code viewer with colour schemes, a legend, and layer and move sliders.',
        'The G-code viewer — colour schemes, legend, layer and move sliders.',
        'The G-code viewer, where you scrub through every layer and quietly judge your own supports.'
      ],
      yue: [
        'G-code 檢視器，有色彩配置、圖例同層數、移動滑桿。',
        'G-code 檢視器 — 色彩配置、圖例、層數同移動滑桿。',
        'G-code 檢視器，你可以逐層拉嚟睇，順便靜靜雞嫌自己支撐做得差。'
      ]
    },
    'screen.device': { en: ['Device'], yue: ['裝置'] },
    'screen.device.body': {
      en: [
        'Live camera, temperatures, fans, axis control, Ink Dispenser and calibration.',
        'Live camera, temperatures, fans, axis control, Ink Dispenser and calibration.',
        'Live camera, temperatures, fans, axis control, Ink Dispenser and calibration — printer television, basically.'
      ],
      yue: [
        '即時鏡頭、溫度、風扇、軸控制、墨水機同校準。',
        '即時鏡頭、溫度、風扇、軸控制、墨水機同校準。',
        '即時鏡頭、溫度、風扇、軸控制、墨水機同校準 — 即係打印機台電視。'
      ]
    },
    'screen.multidevice': { en: ['Multi-device'], yue: ['多裝置'] },
    'screen.multidevice.body': {
      en: [
        'Monitor every printer at a glance, with progress and status.',
        'Monitor every printer at a glance, with progress and status.',
        'Every printer on one wall, with progress and status. Excellent for pretending you are in mission control.'
      ],
      yue: [
        '一眼睇晒所有打印機嘅進度同狀態。',
        '一眼睇晒所有打印機嘅進度同狀態。',
        '成幅牆嘅打印機，進度同狀態一眼睇晒。扮太空總署指揮中心一流。'
      ]
    },
    'screen.project': { en: ['Project'], yue: ['專案'] },
    'screen.project.body': {
      en: [
        'Project files: keyboard-safe pictures, bill of materials, assembly guides and notes, with browser zoom left available.',
        'Project files — keyboard-safe pictures, bill of materials, assembly guides and notes, with browser zoom left available.',
        'Keyboard-safe pictures, bill of materials, assembly guides and notes — everything future-you will wish past-you had written down, without confiscating the zoom controls.'
      ],
      yue: [
        '專案檔案：可以用鍵盤操作嘅圖片、物料清單、組裝指南同筆記，瀏覽器縮放亦照常可用。',
        '專案檔案 — 可以用鍵盤操作嘅圖片、物料清單、組裝指南同筆記，瀏覽器縮放照常可用。',
        '圖片、物料清單、組裝指南同筆記全部可以用鍵盤操作 — 將來嘅你會多謝而家嘅你，個網頁亦唔會夾硬收起縮放掣。'
      ]
    },
    'screen.calibration': { en: ['Calibration'], yue: ['校準'] },
    'screen.calibration.body': {
      en: [
        'Flow dynamics, flow rate, maximum volumetric speed, temperature tower and more.',
        'Flow dynamics, flow rate, maximum volumetric speed, temperature tower and more.',
        'Flow dynamics, flow rate, max volumetric speed, temperature tower — the part where you print small objects to make bigger ones behave.'
      ],
      yue: [
        '流量動態、流量、最大體積速度、溫度塔等等。',
        '流量動態、流量、最大體積速度、溫度塔等等。',
        '流量動態、流量、最大體積速度、溫度塔 — 即係打細嘢，等大嘢聽話嗰個部分。'
      ]
    },
    'screen.filament': { en: ['Ink'], yue: ['墨水'] },
    'screen.filament.body': {
      en: [
        'Manage presets: filter, select and bulk-export inks.',
        'Manage presets — filter, select and bulk-export inks.',
        'Filter, select and bulk-export inks, so the spool graveyard finally has a filing system.'
      ],
      yue: [
        '管理預設：篩選、選取同批量匯出墨水。',
        '管理預設 — 篩選、選取同批量匯出墨水。',
        '篩選、選取、批量匯出墨水，你個線軸墳場終於有個檔案系統。'
      ]
    },
    'screen.settings': { en: ['Settings'], yue: ['設定'] },
    'screen.settings.body': {
      en: [
        'Appearance, presets, network, version history and about.',
        'Appearance, presets, network, version history and about.',
        'Appearance, presets, network, version history and about — the tab everyone visits once and then never leaves.'
      ],
      yue: [
        '外觀、預設、網絡、版本歷史同關於。',
        '外觀、預設、網絡、版本歷史同關於。',
        '外觀、預設、網絡、版本歷史同關於 — 人人話入去睇一眼，然後就唔捨得走。'
      ]
    },
    'screen.multislice': { en: ['Multi-slice'], yue: ['多重切片'] },
    'screen.multislice.body': {
      en: [
        'Slice the plate once for each ink you choose and save one sliced file per ink, ready for the USB drive. Each file is checked for the ink it was really sliced with.',
        'Slice the plate once per chosen ink and save one sliced file for each, ready for the USB drive. Each file is checked for the ink it was really sliced with.',
        'Tick PLA, ABS and whatever else, press once, and get one sliced file per ink for the USB drive. Each file is opened and checked for its real ink, so no file lies about what it is.'
      ],
      yue: [
        '揀幾多款墨水，個盤就切幾多次，每款墨水各自存一個切片檔，可以直接放入打印機嘅 USB 手指。每個檔都會檢查返真正切片用嘅墨水。',
        '揀幾多款墨水就切幾多次，每款各自存一個切片檔，直接放入 USB 手指。每個檔都會檢查返真正用嘅墨水。',
        '剔 PLA、ABS 隨便幾款，㩒一下，每款墨水出一個切片檔放入 USB 手指。每個檔都會打開驗明正身，冇得呃人。'
      ]
    },
    'screen.landrop': { en: ['LAN model drop'], yue: ['LAN 模型投遞'] },
    'screen.landrop.body': {
      en: [
        'A drop box on your own network: anyone on it sends a model from a phone or browser, and Bambu Studio asks you before opening it. No key to copy. The sender page can show your own wording from a wording file kept in that browser only.',
        'A drop box on your network: send a model from a phone or browser, and Bambu Studio asks before it opens anything. No key to copy. The sender page can take a wording file, kept in that browser only.',
        'A drop box on your own Wi-Fi: anyone sends a model from their phone, and Bambu Studio asks you before opening it. No key to copy out of a terminal. Drop your wording file on the page and it talks like you, in that browser only.'
      ],
      yue: [
        '你自己網絡上嘅投遞箱：同一個網絡嘅人用手機或者瀏覽器傳個模型過嚟，Bambu Studio 開之前會先問你。唔使抄密鑰。投遞頁可以用你嘅用語檔，只留喺嗰個瀏覽器。',
        '你網絡上嘅投遞箱：用手機或者瀏覽器傳模型，Bambu Studio 開之前先問你。唔使抄密鑰。投遞頁可以收用語檔，只留喺嗰個瀏覽器。',
        '自己 Wi-Fi 上嘅投遞箱：人哋用手機傳個模型過嚟，Bambu Studio 開之前會問你先。唔使喺終端機抄密鑰。將你嘅用語檔拖落頁面，佢就會講你嘅話，只係喺嗰個瀏覽器。'
      ]
    },
    'screen.smarthome': { en: ['Home Assistant'], yue: ['Home Assistant'] },
    'screen.smarthome.body': {
      en: [
        'Choose an explicit long-lived-token handover or a five-minute local discovery window. Both disclose that the printer access code is transferred.',
        'Choose an explicit long-lived-token handover or a five-minute local discovery window. Both disclose that the printer access code is transferred.',
        'Either hand over a long-lived token yourself, or open a five-minute local discovery window. Both say plainly that the printer access code goes across — no quiet transfers here.'
      ],
      yue: [
        '可以明確交出長期權杖，或者開一個五分鐘嘅本機探索窗口。兩種都會講明打印機存取碼會被傳送。',
        '可以明確交出長期權杖，或者開一個五分鐘嘅本機探索窗口。兩種都會講明打印機存取碼會被傳送。',
        '你可以自己交長期權杖，或者開個五分鐘本機探索窗口。兩種都會白紙黑字話你知打印機存取碼會過檔 — 冇偷雞。'
      ]
    },

    /* -------------------------------------------------------- material you */
    'you.heading': {
      en: ['Material You, all the way down', 'Material You, all the way down', 'Material You, all the way down to the tokens'],
      yue: ['Material You，由頭到尾', 'Material You，由頭到尾', 'Material You，一路貫穿到 token']
    },
    'you.body': {
      en: [
        'Theme, density and accent are first-class settings. Choose a seed colour and the site derives a full tonal ramp for primary, containers and state layers, live, with no reload.',
        'Theme, density and accent are first-class settings. Pick a seed colour and a full tonal ramp for primary, containers and state layers is derived live, with no reload.',
        'Theme, density and accent are proper settings, not afterthoughts. Pick a seed colour and the whole tonal ramp — primary, containers, state layers — is derived on the spot, no reload.',
        'Theme, density and accent are proper settings, not afterthoughts bolted on at the end. Pick a seed colour and the entire tonal ramp regenerates on the spot. No reload, no flicker, no apology.',
        'Theme, density and accent are proper settings, not afterthoughts bolted on the night before shipping. Pick a seed colour and the entire tonal ramp regenerates while you watch — no reload, no flash of unstyled regret.'
      ],
      yue: [
        '主題、密度同重點色都係一級設定。揀隻種子色，主色、容器同狀態層嘅完整色階即時生成，唔使重新載入。',
        '主題、密度同重點色都係一級設定。揀隻種子色，主色、容器、狀態層嘅完整色階即場生成，唔使重新載入。',
        '主題、密度、重點色都係認真嘅設定，唔係事後補鑊。揀隻種子色，成條色階即刻生成，唔使 reload。',
        '主題、密度、重點色都係認真設定，唔係最後一晚先補上去嗰啲。揀隻種子色，成條色階即場重生，唔 reload、唔閃、唔使講對唔住。',
        '主題、密度、重點色全部係正經設定，唔係出貨前一晚先貼上去嗰啲。揀隻種子色，成條色階當住你面前重生 — 唔 reload、唔閃白光、唔使事後道歉。'
      ]
    },
    'you.theme': { en: ['Theme'], yue: ['主題'] },
    'you.density': { en: ['Density'], yue: ['密度'] },
    'you.accent': { en: ['Accent'], yue: ['重點色'] },
    'you.light': { en: ['Light'], yue: ['淺色'] },
    'you.dark': { en: ['Dark'], yue: ['深色'] },
    'you.comfortable': { en: ['Comfortable'], yue: ['寬鬆'] },
    'you.compact': { en: ['Compact'], yue: ['緊湊'] },
    'you.try': { en: ['Try it live', 'Try it live', 'Go on, poke it'], yue: ['即時試玩', '即時試玩', '試下撳兩下'] },

    /* ------------------------------------------------------------ download */
    'download.heading': {
      en: ['Download', 'Download', 'Get the Windows build'],
      yue: ['下載', '下載', '攞 Windows 版']
    },
    'download.body': {
      en: [
        'Every push that passes its tests publishes a uniquely tagged GitHub Release with a real Windows installer, its SHA-256 checksum, and a CycloneDX SBOM.',
        'Every push that passes its tests publishes a uniquely tagged GitHub Release carrying a real Windows installer, its SHA-256 checksum, and a CycloneDX SBOM.',
        'Every push that passes its tests ships a uniquely tagged release: a real installer, its SHA-256 checksum and a CycloneDX SBOM. A push that fails its tests ships nothing at all.',
        'Every push that passes its tests ships a uniquely tagged release — real installer, SHA-256 checksum, CycloneDX SBOM. A push that fails its tests ships absolutely nothing, which is the point.',
        'Every push that passes its tests ships a uniquely tagged release — real installer, SHA-256 checksum, CycloneDX SBOM, the lot. A push that fails its tests ships nothing whatsoever, and that silence is the feature.'
      ],
      yue: [
        '每次通過測試嘅推送都會發佈一個獨立標籤嘅 GitHub Release，附有真實 Windows 安裝程式、SHA-256 檢查碼同 CycloneDX SBOM。',
        '每次通過測試嘅推送都會發佈一個獨立標籤嘅 GitHub Release，帶住真實 Windows 安裝程式、SHA-256 檢查碼同 CycloneDX SBOM。',
        '每次通過測試嘅推送都會出一個獨立標籤版本：真安裝程式、SHA-256、CycloneDX SBOM。測試唔過嘅推送，一件都唔會出。',
        '每次通過測試嘅推送都會出一個獨立標籤版本 — 真安裝程式、SHA-256、CycloneDX SBOM，樣樣齊。測試唔過就一件都唔出，呢個就係重點。',
        '每次通過測試嘅推送都會出一個獨立標籤版本 — 真安裝程式、SHA-256、CycloneDX SBOM，一件都唔少。測試唔過就靜靜雞乜都唔出，嗰份靜就係功能嚟。'
      ]
    },
    'download.latest': { en: ['Latest release'], yue: ['最新版本'] },
    'download.assets': { en: ['Attached files'], yue: ['附帶檔案'] },
    'download.verify.heading': {
      en: ['Verify before you run it', 'Verify before you run it', 'Check it before you trust it'],
      yue: ['執行前先驗證', '執行前先驗證', '信之前先查清楚']
    },
    'download.verify.body': {
      en: [
        'Compare the downloaded installer against the published SHA-256, or verify the build attestation with the GitHub CLI. Both commands are shown below and run locally.',
        'Compare the downloaded installer against the published SHA-256, or verify the build attestation with the GitHub CLI. Both commands run locally and are shown below.',
        'Compare your download against the published SHA-256, or ask the GitHub CLI to verify the build attestation. Both commands run on your own machine — copy either one.',
        'Compare your download against the published SHA-256, or make the GitHub CLI check the build attestation for you. Both run on your own machine, and neither phones anyone.',
        'Compare your download against the published SHA-256, or let the GitHub CLI interrogate the build attestation on your behalf. Both run on your own machine and neither one phones home to tell on you.'
      ],
      yue: [
        '將下載到嘅安裝程式同已公佈嘅 SHA-256 對照，或者用 GitHub CLI 驗證建置證明。兩條指令都喺本機執行，列喺下面。',
        '將下載到嘅安裝程式同已公佈嘅 SHA-256 對照，或者用 GitHub CLI 驗證建置證明。兩條指令都喺本機行，列喺下面。',
        '將你下載嘅檔案同公佈咗嘅 SHA-256 對一對，或者叫 GitHub CLI 幫你查建置證明。兩條都喺你自己部機行，隨便抄一條。',
        '將你下載嘅檔案同公佈咗嘅 SHA-256 對一對，或者叫 GitHub CLI 幫你盤問建置證明。兩條都喺你自己部機行，冇一條會通水俾人。',
        '將你下載嘅檔案同公佈咗嘅 SHA-256 對一對，或者叫 GitHub CLI 幫你盤問吓個建置證明。兩條都喺你自己部機行，冇一條會偷偷通水話你落咗架。'
      ]
    },
    'download.size': { en: ['Size'], yue: ['大小'] },
    'download.published': { en: ['Published'], yue: ['發佈時間'] },
    'download.commit': { en: ['Commit'], yue: ['提交'] },
    'download.workflow': { en: ['CI run'], yue: ['CI 執行'] },
    'download.allreleases': { en: ['All releases'], yue: ['全部版本'] },

    /* ----------------------------------------------------------- changelog */
    'changelog.heading': {
      en: ['Changelog', 'Changelog', 'Everything that shipped'],
      yue: ['更新日誌', '更新日誌', '出過嘅嘢全部喺度']
    },
    'changelog.body': {
      en: [
        'Every published release, newest first. Versions, dates, commits and attached files are read from the GitHub Releases API; change lines are the commit subjects between each release tag.',
        'Every published release, newest first. Versions, dates, commits and attached files come from the GitHub Releases API; change lines are the commit subjects between each release tag.',
        'Every release this fork has published, newest first. Versions, dates, commits and files come straight from the Releases API; the change lines are the actual commit subjects between tags — nothing here is written by hand.',
        'Every release this fork has ever published, newest first. Versions, dates, commits and files come straight from the Releases API, and the change lines are the real commit subjects between tags. Nothing is hand-written, so nothing is flattering.',
        'Every release this fork has ever published, newest first. Versions, dates, commits and files come straight from the Releases API, and the change lines are the genuine commit subjects between tags — nobody polished them, so they are as flattering as a passport photo.'
      ],
      yue: [
        '所有已發佈版本，最新排先。版本、日期、提交同附件由 GitHub Releases API 讀取；變更行係兩個版本標籤之間嘅提交標題。',
        '所有已發佈版本，最新排先。版本、日期、提交同附件由 GitHub Releases API 攞；變更行係兩個標籤之間嘅提交標題。',
        '呢個分支出過嘅所有版本，最新排先。版本、日期、提交、檔案全部直接由 Releases API 攞；變更行係標籤之間真實嘅提交標題，冇一行係人手寫。',
        '呢個分支出過嘅所有版本，最新排先。版本、日期、提交、檔案全部直接由 Releases API 攞，變更行係標籤之間真實提交標題。冇人執過靚，所以都幾老實。',
        '呢個分支出過嘅所有版本，最新排先。全部資料直接由 Releases API 攞，變更行係標籤之間原汁原味嘅提交標題 — 冇人執過靚，靚仔程度大概等同你張回鄉證相。'
      ]
    },
    'changelog.filters': { en: ['Search and filters'], yue: ['搜尋同篩選'] },
    'changelog.search': { en: ['Search changelog'], yue: ['搜尋更新日誌'] },
    'changelog.from': { en: ['From date'], yue: ['起始日期'] },
    'changelog.to': { en: ['To date'], yue: ['結束日期'] },
    'changelog.calendar': { en: ['Open calendar'], yue: ['開啟日曆'] },
    'changelog.preset.all': { en: ['All time'], yue: ['全部時間'] },
    'changelog.preset.7': { en: ['Last 7 days'], yue: ['最近 7 日'] },
    'changelog.preset.30': { en: ['Last 30 days'], yue: ['最近 30 日'] },
    'changelog.preset.90': { en: ['Last 90 days'], yue: ['最近 90 日'] },
    'changelog.dateformat': {
      en: [
        "Type a date as YYYY-MM-DD, or use the calendar.",
        "Type a date as YYYY-MM-DD, or pick one from the calendar.",
        "Type YYYY-MM-DD, or let the calendar do the typing."
      ],
      yue: [
        "可以打 YYYY-MM-DD 格式，或者用日曆揀。",
        "打 YYYY-MM-DD，或者用日曆揀一個。",
        "打 YYYY-MM-DD，唔想打就用日曆幫你揀。"
      ]
    },
    'changelog.dateinvalid': {
      en: [
        'That date was not understood, so the filter was left unchanged. Expected YYYY-MM-DD.',
        'That date was not understood, so the filter is unchanged. Expected format: YYYY-MM-DD.',
        'That date did not parse, so nothing was filtered. What we understand is YYYY-MM-DD.',
        'That date did not parse, so the filter stayed where it was. YYYY-MM-DD is the format that works.',
        'That date defeated the parser, so the filter stayed exactly where it was. YYYY-MM-DD is the magic shape.'
      ],
      yue: [
        '睇唔明呢個日期，所以篩選冇改。格式應該係 YYYY-MM-DD。',
        '睇唔明呢個日期，篩選維持原狀。格式係 YYYY-MM-DD。',
        '呢個日期解析唔到，所以乜都冇篩。我哋識睇嘅係 YYYY-MM-DD。',
        '呢個日期解析唔到，篩選原封不動。YYYY-MM-DD 先至行得通。',
        '呢個日期打敗咗個解析器，篩選文風不動。YYYY-MM-DD 先至係通行證。'
      ]
    },
    'changelog.empty': {
      en: [
        'No releases match the current search and date filter.',
        'No releases match the current search and date filter.',
        'Nothing matches that search inside that date range. Widen one of them.',
        'Nothing matches that search inside that date range. Loosen one of them and try again.',
        'Nothing survived that search plus that date range. One of the two is being unreasonable — loosen it.'
      ],
      yue: [
        '冇版本符合目前嘅搜尋同日期篩選。',
        '冇版本符合目前嘅搜尋同日期篩選。',
        '喺呢個日期範圍入面搵唔到符合嘅嘢。放寬其中一樣啦。',
        '喺呢個日期範圍入面乜都搵唔到。放寬其中一樣再試。',
        '呢個搜尋加呢個日期範圍，殺到一個唔剩。兩樣入面總有一樣太苛刻，放鬆啲啦。'
      ]
    },
    'changelog.nochanges': {
      en: [
        'No commits were recorded between this release and the one before it.',
        'No commits were recorded between this release and the one before it.',
        'No commits were recorded between this release and the previous one.',
        'Not one commit was recorded between this release and the previous one.',
        'Not one single commit was recorded between this release and the last one.'
      ],
      yue: [
        '呢個版本同上一個版本之間冇記錄到任何提交。',
        '呢個版本同上一個版本之間冇記錄到任何提交。',
        '呢個版本同上一個之間冇記錄到提交。',
        '呢個版本同上一個之間，一個提交都冇記錄到。',
        '呢個版本同上一個之間，一個提交都搵唔返。'
      ]
    },
    'changelog.samecommit': {
      en: [
        'This release was published from the same commit as the one before it.',
        'This release was published from the same commit as the one before it.',
        'Same commit as the previous release — a new tag on identical code.',
        'Same commit as the previous release. New tag, identical code, no drama.',
        'Same commit as the previous release. New tag, identical code, zero drama.'
      ],
      yue: [
        '呢個版本同上一個版本用同一個提交發佈。',
        '呢個版本同上一個版本用同一個提交發佈。',
        '同上一個版本同一個提交 — 新標籤、一樣嘅程式碼。',
        '同上一個版本同一個提交。新標籤、一模一樣嘅程式碼、冇故事。',
        '同上一個版本同一個提交。新標籤、一模一樣嘅程式碼、零劇情。'
      ]
    },
    'changelog.baseline': {
      en: [
        "Oldest published release — there is no earlier release to compare it against.",
        "The oldest published release, so there is nothing earlier to compare it against.",
        "The oldest release there is. Nothing came before it, so there is nothing to diff against."
      ],
      yue: [
        "最早發佈嘅版本 — 冇更早嘅版本可以比較。",
        "最早發佈嗰個版本，所以冇更早嘅可以比。",
        "最早嗰個版本。前面乜都冇，自然冇得比。"
      ]
    },
    'changelog.count': { en: ['{shown} of {total} releases'], yue: ['{total} 個版本中顯示 {shown} 個'] },
    'changelog.export': { en: ['Export Markdown'], yue: ['匯出 Markdown'] },
    'changelog.copy': { en: ['Copy view'], yue: ['複製目前檢視'] },
    'changelog.derivation': {
      en: [
        "Change categories are derived mechanically from each commit subject’s leading verb.",
        "Change categories come mechanically from each commit subject’s leading verb.",
        "Those category badges are guessed from each commit subject’s first word — a machine did it, not a human."
      ],
      yue: [
        "變更分類係機械式由每個提交標題嘅開頭動詞推導出嚟。",
        "變更分類係由每個提交標題嘅第一個動詞機械式推出嚟。",
        "嗰啲分類牌係靠提交標題第一個字估出嚟 — 機器做嘅，唔係人揀嘅。"
      ]
    },
    'changelog.cat.added': { en: ['Added'], yue: ['新增'] },
    'changelog.cat.fixed': { en: ['Fixed'], yue: ['修正'] },
    'changelog.cat.changed': { en: ['Changed'], yue: ['變更'] },
    'changelog.cat.removed': { en: ['Removed'], yue: ['移除'] },
    'changelog.cat.documented': { en: ['Documented'], yue: ['文件'] },

    /* --------------------------------------------------------------- regex */
    'regex.heading': {
      en: ['Regex lab', 'Regex lab', 'Regex lab — build it, do not guess it'],
      yue: ['正則實驗室', '正則實驗室', '正則實驗室 — 砌出嚟，唔好靠估']
    },
    'regex.body': {
      en: [
        'Build a pattern from labelled pieces or type it directly. The engine is the browser’s own ECMAScript RegExp, so what matches here is exactly what matches in every search field on this site.',
        'Build a pattern from labelled pieces or type it directly. The engine is the browser’s ECMAScript RegExp, so what matches here matches identically in every search field on this site.',
        'Assemble a pattern from labelled pieces, or type it raw. The engine is your browser’s own ECMAScript RegExp — what matches here matches the same way in every search field on this site.',
        'Assemble a pattern from labelled pieces, or type it raw if you are feeling brave. It runs on your browser’s own ECMAScript RegExp, so what matches here matches identically everywhere else on this site.',
        'Assemble a pattern from labelled pieces, or type it raw if you fancy your chances. It runs on your browser’s own ECMAScript RegExp — so whatever it matches here, it matches exactly the same everywhere else on this site.'
      ],
      yue: [
        '可以用標籤化嘅零件砌出模式，亦可以直接打。引擎係瀏覽器本身嘅 ECMAScript RegExp，所以喺呢度襯到嘅嘢，喺本站每個搜尋框都一模一樣襯到。',
        '可以用標籤化零件砌模式，亦可以直接打。引擎係瀏覽器本身嘅 ECMAScript RegExp，喺呢度襯到嘅，喺本站每個搜尋框都一樣。',
        '用零件砌，或者直接打生粗。引擎係你部瀏覽器嘅 ECMAScript RegExp — 呢度襯到嘅嘢，全站每個搜尋框都一樣襯到。',
        '用零件砌，夠膽就直接打生粗。行嘅係你部瀏覽器自己嘅 ECMAScript RegExp，呢度襯到乜，全站其他地方都襯到一模一樣嘅嘢。',
        '用零件砌，覺得自己好打得就直接打生粗。行嘅係你部瀏覽器自己嘅 ECMAScript RegExp — 呢度襯到乜，全站其他地方都照襯，一個字都唔會走漏。'
      ]
    },
    'regex.engine': { en: ['Engine: ECMAScript RegExp (this browser)'], yue: ['引擎：ECMAScript RegExp（本瀏覽器）'] },
    'regex.pattern': { en: ['Pattern'], yue: ['模式'] },
    'regex.flags': { en: ['Flags'], yue: ['旗標'] },
    'regex.sample': { en: ['Sample text'], yue: ['測試文字'] },
    'regex.matches': { en: ['Matches'], yue: ['命中'] },
    'regex.groups': { en: ['Capture groups'], yue: ['擷取組'] },
    'regex.nomatch': {
      en: [
        'The pattern is valid and matches nothing in this sample.',
        'The pattern is valid and matches nothing in this sample.',
        'Valid pattern, zero matches in this sample. Both of those are facts, neither is a bug.',
        'Valid pattern, zero matches. Nothing is broken; the sample simply refuses to co-operate.',
        'Valid pattern, zero matches. Nothing is broken — the sample text is just refusing to play along.'
      ],
      yue: [
        '呢個模式有效，但喺呢段測試文字入面冇任何命中。',
        '呢個模式有效，但喺呢段測試文字入面冇任何命中。',
        '模式正確，命中零個。兩樣都係事實，唔係 bug。',
        '模式正確，命中零個。乜都冇壞，係段文字唔肯合作啫。',
        '模式正確，命中零個。乜都冇壞 — 純粹係段測試文字唔肯就你。'
      ]
    },
    'regex.invalid': {
      en: [
        'The pattern is not valid and was not applied. The engine reported: {message}',
        'The pattern is not valid and was not applied. The engine reported: {message}',
        'That pattern will not compile, so nothing was searched. The engine says: {message}',
        'That pattern refuses to compile, so no search ran. The engine’s exact words: {message}',
        'That pattern point-blank refuses to compile, so no search ran at all. The engine’s exact words: {message}'
      ],
      yue: [
        '呢個模式無效，冇被套用。引擎回報：{message}',
        '呢個模式無效，冇被套用。引擎回報：{message}',
        '呢個模式編譯唔到，所以乜都冇搜尋過。引擎話：{message}',
        '呢個模式死都唔肯編譯，所以冇行過搜尋。引擎原話：{message}',
        '呢個模式死都唔肯編譯，一次搜尋都冇行過。引擎原話一字不改：{message}'
      ]
    },
    'regex.timeout': {
      en: [
        'Evaluation was stopped after {ms} ms and no results were produced. The pattern and sample were left unchanged; simplify the pattern or shorten the sample.',
        'Evaluation was stopped after {ms} ms and produced no results. Your pattern and sample are unchanged; simplify the pattern or shorten the sample.',
        'We stopped the match after {ms} ms, so there are no results. Your pattern and sample are untouched — simplify the pattern or cut the sample down.',
        'We pulled the plug after {ms} ms, so there are no results. Your pattern and sample are untouched; that pattern is backtracking itself into a corner.',
        'We pulled the plug after {ms} ms, so there are no results. Your pattern and sample are untouched — that pattern was backtracking itself into a corner and taking your CPU along for company.'
      ],
      yue: [
        '運算喺 {ms} 毫秒後被中止，冇產生任何結果。模式同測試文字保持原狀；請簡化模式或者縮短文字。',
        '運算喺 {ms} 毫秒後被中止，冇任何結果。模式同文字保持原狀；請簡化模式或者縮短文字。',
        '{ms} 毫秒之後我哋叫停咗，所以冇結果。你嘅模式同文字原封不動 — 簡化個模式或者剪短段文字。',
        '{ms} 毫秒之後我哋直接拔咗插頭，所以冇結果。你嘅模式同文字原封不動；個模式回溯到自己捐晒入死角。',
        '{ms} 毫秒之後我哋直接拔咗插頭，所以冇結果。你嘅模式同文字原封不動 — 個模式回溯到捐晒入死角，仲要拉埋你部 CPU 落水。'
      ]
    },
    'regex.needsunicode': {
      en: [
        'No matches. This pattern uses \\p{…}, which needs the u flag to mean a Unicode property; without it the engine reads it as literal characters.',
        'No matches. This pattern uses \\p{…}, which needs the u flag to mean a Unicode property — without it the engine reads it as literal characters.',
        'No matches, and here is why: \\p{…} only means a Unicode property with the u flag on. Without it the engine is hunting for a literal “p{”.',
        'No matches, and it is not your fault: \\p{…} only means a Unicode property with the u flag on. Without it the engine is politely hunting for a literal “p{”.',
        'No matches, and it is not your fault: \\p{…} only means a Unicode property when u is ticked. Without it the engine is out there hunting for a literal “p{” like it is 1999.'
      ],
      yue: [
        '冇命中。呢個模式用咗 \\p{…}，要開 u 旗標先會當佢係 Unicode 屬性；唔開嘅話引擎會當佢係普通字元。',
        '冇命中。呢個模式用咗 \\p{…}，要開 u 旗標先會當佢係 Unicode 屬性 — 唔開就當普通字元。',
        '冇命中，原因喺度：\\p{…} 一定要開 u 旗標先當 Unicode 屬性。唔開嘅話引擎係喺度搵緊個「p{」字面。',
        '冇命中，唔關你事：\\p{…} 一定要剔咗 u 先當 Unicode 屬性。唔剔嘅話引擎好禮貌咁去搵個「p{」字面。',
        '冇命中，唔關你事：\\p{…} 一定要剔咗 u 先當 Unicode 屬性。唔剔嘅話引擎就會好認真咁去搵個「p{」字面，搵到天光。'
      ]
    },
    'regex.unsafe': {
      en: [
        'This pattern nests one quantifier inside another, which can take exponential time, so it was not run. The pattern and sample were left unchanged.',
        'This pattern nests one quantifier inside another, which can take exponential time, so it was not run. Your pattern and sample are unchanged.',
        'That pattern puts a quantifier inside a quantified group — the shape that goes exponential — so we did not run it. Nothing was changed.',
        'That pattern puts a quantifier inside a quantified group, which is the classic way to make a regex take until Thursday. Not run; nothing changed.',
        'That pattern puts a quantifier inside a quantified group — the classic recipe for a regex that finishes some time next Thursday. Not run, nothing changed.'
      ],
      yue: [
        '呢個模式喺數量詞入面再套數量詞，可能會用指數時間，所以冇執行。模式同測試文字保持原狀。',
        '呢個模式喺數量詞入面再套數量詞，可能會用指數時間，所以冇執行。模式同文字保持原狀。',
        '呢個模式喺已加數量詞嘅群組入面再加數量詞 — 就係會爆炸嗰種 — 所以冇行。乜都冇改。',
        '呢個模式喺已加數量詞嘅群組入面再加數量詞，經典嘅「行到下星期四」寫法。冇行，乜都冇改。',
        '呢個模式喺已加數量詞嘅群組入面再加數量詞，經典嘅「行到下星期四先有答案」寫法。冇行，乜都冇改。'
      ]
    },
    'regex.enginefailed': {
      en: [
        'The sandboxed evaluator could not start, so this ran on the page instead. The browser reported: {message}',
        'The sandboxed evaluator could not start, so this ran on the page instead. The browser reported: {message}',
        'The sandboxed evaluator refused to start, so matching fell back to the page. Your pattern was never judged. The browser said: {message}',
        'The sandboxed evaluator refused to start, so matching fell back to the page on a smaller sample. Nothing is wrong with your pattern. The browser said: {message}',
        'The sandboxed evaluator flat-out refused to start, so matching fell back to the page on a smaller sample. Your pattern is innocent. The browser said: {message}'
      ],
      yue: [
        '沙盒運算器啟動唔到，所以改咗喺頁面直接行。瀏覽器回報：{message}',
        '沙盒運算器啟動唔到，所以改咗喺頁面直接行。瀏覽器回報：{message}',
        '沙盒運算器唔肯啟動，改用頁面內比對。你個模式根本未被判過。瀏覽器話：{message}',
        '沙盒運算器唔肯啟動，改用頁面內比對，樣本亦細咗。你個模式冇問題。瀏覽器話：{message}',
        '沙盒運算器死都唔肯啟動，唯有喺頁面內用細樣本比對。你個模式係無辜嘅。瀏覽器話：{message}'
      ]
    },
    'regex.unsupported': {
      en: [
        'Regular-expression search is unavailable because this browser will not create the sandboxed evaluator; plain text search is still available.',
        'Regular-expression search is unavailable because this browser will not create the sandboxed evaluator. Plain text search still works.',
        'Regex search is off here: this browser will not create the sandboxed evaluator, and running one unsandboxed could freeze the tab. Plain text still works.',
        'Regex search is off here — this browser will not create the sandboxed evaluator, and running one unsandboxed could freeze the tab. Plain text still works fine.',
        'Regex search is off here: this browser refuses to create the sandboxed evaluator, and running one unsandboxed is how you freeze a tab. Plain text still works fine.'
      ],
      yue: [
        '呢部瀏覽器唔肯建立沙盒運算器，所以正則搜尋用唔到；純文字搜尋照常可用。',
        '呢部瀏覽器唔肯建立沙盒運算器，所以正則搜尋用唔到。純文字搜尋照常。',
        '呢度關咗正則搜尋：瀏覽器唔肯開沙盒，冇沙盒行落去可能會卡死成個分頁。純文字照用。',
        '呢度關咗正則搜尋 — 瀏覽器唔肯開沙盒，冇沙盒行落去可能會卡死成個分頁。純文字照用得。',
        '呢度關咗正則搜尋：瀏覽器死都唔肯開沙盒，而冇沙盒硬行就係卡死分頁嘅標準做法。純文字照用得。'
      ]
    },
    'regex.toolong': {
      en: ['The sample was truncated to {limit} characters before matching, to keep this page responsive.'],
      yue: ['測試文字喺比對前被截短到 {limit} 個字元，以保持頁面暢順。']
    },
    'regex.mode.plain': { en: ['Plain text'], yue: ['純文字'] },
    'regex.mode.regex': { en: ['Regular expression'], yue: ['正則表達式'] },
    'regex.open': { en: ['Open regex builder'], yue: ['開啟正則產生器'] },
    'listbox.search': { en: ['Search options'], yue: ['搜尋選項'] },
    'listbox.close': { en: ['Close list'], yue: ['關閉清單'] },
    'listbox.empty': {
      en: [
        'Nothing matches. Try other words or clear the search.',
        'Nothing in this list matches yet. Try other words, or clear the search.',
        'Nothing here by that name. Try other words, or clear the search and see them all.'
      ],
      yue: [
        '冇符合嘅選項。試吓第啲字，或者清除搜尋。',
        '呢個清單暫時冇符合嘅選項。試吓第啲字，或者清除搜尋。',
        '冇叫呢個名嘅選項喎。試吓第啲字，或者清除搜尋睇晒全部。'
      ]
    },
    'regex.insert': { en: ['Insert'], yue: ['插入'] },
    'regex.copy': { en: ['Copy pattern'], yue: ['複製模式'] },
    'regex.export': { en: ['Export pattern'], yue: ['匯出模式'] },
    'regex.apply': { en: ['Use this pattern'], yue: ['使用呢個模式'] },
    'regex.clear': { en: ['Clear'], yue: ['清除'] },
    'regex.part.literal': { en: ['Literal text'], yue: ['字面文字'] },
    'regex.part.class': { en: ['Character class'], yue: ['字元類別'] },
    'regex.part.anchor': { en: ['Anchor'], yue: ['錨點'] },
    'regex.part.group': { en: ['Group'], yue: ['群組'] },
    'regex.part.alternation': { en: ['Alternation'], yue: ['擇一'] },
    'regex.part.quantifier': { en: ['Quantifier'], yue: ['數量詞'] },
    'regex.escapenote': {
      en: [
        "Literal text is escaped for you, so . and ? mean themselves.",
        "Literal text is escaped for you, so . and ? mean exactly themselves.",
        "Literal text gets escaped on the way in, so a full stop stays a full stop."
      ],
      yue: [
        "字面文字會自動加逸出字元，所以 . 同 ? 就係佢自己。",
        "字面文字會自動加逸出字元，所以 . 同 ? 就真係代表佢自己。",
        "字面文字入嚟嗰陣會自動逸出，個句號就一世都係句號。"
      ]
    },

    /* ------------------------------------------------------------ settings */
    'settings.heading': { en: ['Settings'], yue: ['設定'] },
    'settings.body': {
      en: [
        'Every setting here is stored in this browser only and applies immediately.',
        'Every setting here is stored in this browser only and applies immediately.',
        'Everything here saves to this browser and nowhere else, and applies the moment you change it.',
        'Everything here saves to this browser and nowhere else, and applies the instant you touch it. No account, no sync, no server.',
        'Everything here saves to this browser and nowhere else, and applies the instant you touch it. No account, no sync, no server quietly taking notes.'
      ],
      yue: [
        '呢度嘅設定淨係存喺呢部瀏覽器，改完即刻生效。',
        '呢度嘅設定淨係存喺呢部瀏覽器，改完即刻生效。',
        '呢度所有設定只存喺呢部瀏覽器，改嗰下就即刻生效。',
        '呢度所有設定只存喺呢部瀏覽器，一改即刻生效。冇帳戶、冇同步、冇伺服器。',
        '呢度所有設定只存喺呢部瀏覽器，一改即刻生效。冇帳戶、冇同步、亦冇伺服器喺後面靜靜雞抄低你做過乜。'
      ]
    },
    'settings.search': { en: ['Search settings'], yue: ['搜尋設定'] },
    'settings.search.hint': {
      en: [
        "Searches every settings group, including the ones not currently open.",
        "Searches every settings group, including the ones you have not opened.",
        "Searches every group here, even the ones you have not scrolled to yet."
      ],
      yue: [
        "會搜尋所有設定分組，包括而家未打開嗰啲。",
        "會搜尋所有設定分組，連你未開過嗰啲都搵。",
        "呢度所有分組都會搵，連你未碌到落去嗰啲都計。"
      ]
    },
    'settings.search.elsewhere': {
      en: ['{count} more match(es) in {group}.'],
      yue: ['喺「{group}」仲有 {count} 個符合項。']
    },
    'settings.search.empty': {
      en: [
        'No setting matches that search.',
        'No setting matches that search.',
        'No setting answers to that name. Try a shorter word.',
        'No setting answers to that name. Try a shorter word, or switch on regex.',
        'Not one setting answers to that name. Try a shorter word, or flip on regex and get properly clever.'
      ],
      yue: [
        '冇設定符合呢個搜尋。',
        '冇設定符合呢個搜尋。',
        '冇設定應呢個名。試下打短啲。',
        '冇設定應呢個名。試下打短啲，或者開埋正則。',
        '一個設定都唔應呢個名。試下打短啲，或者開埋正則玩大佢。'
      ]
    },
    'settings.group.language': { en: ['Language and tone'], yue: ['語言同語氣'] },
    'settings.group.appearance': { en: ['Appearance'], yue: ['外觀'] },
    'settings.group.typography': { en: ['Typography'], yue: ['字型'] },
    'settings.group.elements': { en: ['Element appearance'], yue: ['個別元件外觀'] },
    'settings.group.notifications': { en: ['Notifications'], yue: ['通知'] },
    'settings.group.data': { en: ['Stored data'], yue: ['已儲存資料'] },
    'settings.language.mode': { en: ['Language mode'], yue: ['語言模式'] },
    'settings.language.desc': {
      en: [
        "English, Hong Kong Cantonese, or both together.",
        "English, Hong Kong Cantonese, or both at once.",
        "English, Hong Kong Cantonese, or both at once if you cannot choose."
      ],
      yue: [
        "英文、香港廣東話，或者兩種一齊顯示。",
        "英文、香港廣東話，或者兩樣一齊嚟。",
        "英文、香港廣東話，揀唔到就兩樣一齊要。"
      ]
    },
    'settings.funny.en': { en: ['Funny level — English'], yue: ['搞笑程度 — 英文'] },
    'settings.funny.yue': { en: ['Funny level — Cantonese'], yue: ['搞笑程度 — 廣東話'] },
    'settings.funny.desc': {
      en: [
        'Sets the tone of the text this site renders in that language. Level 1 is fully professional; level 5 is maximum playfulness. It applies to every message, including errors, warnings and destructive confirmations. It never changes what a message says has happened or what will be affected.',
        'Sets the tone of every string this site renders in that language. Level 1 is fully professional, level 5 is maximum playfulness, and it applies to every message — errors, warnings and destructive confirmations included. It never changes what actually happened or what will be affected.'
      ],
      yue: [
        '控制本站用嗰種語言寫嘅文字語氣。第 1 級完全專業，第 5 級最玩得。所有訊息都受影響，包括錯誤、警告同破壞性確認。但佢永遠唔會改變訊息講嘅事實同影響範圍。',
        '控制本站用嗰種語言寫嘅文字語氣。第 1 級一本正經，第 5 級玩到盡，所有訊息都計 — 錯誤、警告、刪嘢確認全部有份。但事實同影響範圍永遠唔會被改動。'
      ]
    },
    'settings.funny.level1': { en: ['1 · Serious'], yue: ['1 · 認真'] },
    'settings.funny.level5': { en: ['5 · Maximum'], yue: ['5 · 玩到盡'] },
    'settings.funny.current': { en: ['Level {level} of 5'], yue: ['第 {level} 級（共 5 級）'] },
    'settings.funny.preview': { en: ['Preview'], yue: ['預覽'] },
    'settings.theme': { en: ['Theme'], yue: ['主題'] },
    'settings.theme.desc': {
      en: [
        "Light or dark surfaces.",
        "Light or dark surfaces.",
        "Light or dark. There is no third option and there never will be."
      ],
      yue: [
        "淺色或深色表面。",
        "淺色定深色表面。",
        "淺色定深色。冇第三個選擇，將來都唔會有。"
      ]
    },
    'settings.density': { en: ['Density'], yue: ['密度'] },
    'settings.density.desc': {
      en: [
        "Comfortable or compact spacing.",
        "Comfortable or compact spacing.",
        "Comfortable, or compact for when the screen is small and the day is long."
      ],
      yue: [
        "寬鬆或者緊湊嘅間距。",
        "寬鬆定緊湊嘅間距。",
        "寬鬆，或者當個芒細、個日又長嗰陣揀緊湊。"
      ]
    },
    'settings.accent': { en: ['Accent seed colour'], yue: ['重點種子色'] },
    'settings.accent.desc': {
      en: [
        "The seed the whole tonal palette is derived from.",
        "The seed colour the whole tonal palette is derived from.",
        "One colour goes in; a whole tonal palette comes out."
      ],
      yue: [
        "成套色階由呢隻種子色推導出嚟。",
        "成套色階由呢隻種子色生成。",
        "入一隻色，出成套色階。"
      ]
    },
    'settings.accent.custom': { en: ['Custom seed colour'], yue: ['自訂種子色'] },
    'settings.font.family': { en: ['UI font'], yue: ['介面字型'] },
    'settings.font.family.desc': {
      en: [
        "Bundled Roboto, or a font already installed on this computer. Chinese text falls back to a CJK-capable face automatically.",
        "Bundled Roboto, or a font already installed on this computer. Chinese text falls back to a CJK-capable face automatically.",
        "Bundled Roboto, or whatever this computer already has. Chinese always falls back to a face that can actually draw it — a Latin-only font would render it as tofu."
      ],
      yue: [
        "內附 Roboto，或者你部電腦已安裝嘅字型。中文會自動退回支援中文嘅字型。",
        "內附 Roboto，或者你部機已經有嘅字型。中文會自動退回識畫中文嘅字型。",
        "內附 Roboto，或者你部機本身有嘅字型。中文一定會退返去畫得到中文嘅字型 — 唔係就變成一格格豆腐。"
      ]
    },
    'settings.font.size': { en: ['Text size'], yue: ['文字大小'] },
    'settings.font.size.desc': {
      en: [
        "Scales every text style on the site.",
        "Scales every text style on the site.",
        "Scales every text style at once — one number, whole site."
      ],
      yue: [
        "會縮放全站每種文字樣式。",
        "會縮放全站每種文字樣式。",
        "一個數字，全站文字一齊大細。"
      ]
    },
    'settings.font.weight': { en: ['Body weight'], yue: ['內文字重'] },
    'settings.font.weight.desc': {
      en: [
        "Weight used for body copy.",
        "Weight used for body copy.",
        "How heavy the body text sits. Headings keep their own weight."
      ],
      yue: [
        "內文使用嘅字重。",
        "內文用嘅字重。",
        "內文有幾粗。標題自己有自己嘅字重，唔跟。"
      ]
    },
    'settings.elements.desc': {
      en: [
        "Restyle one surface at a time, including each tab on its own. Every element keeps its own saved values and resets on its own, and only the properties a surface actually uses are offered.",
        "Restyle one surface at a time — including each tab on its own. Every element keeps its own saved values and resets on its own, and only the properties a surface actually uses are offered.",
        "Restyle one surface at a time, right down to a single tab. Each element remembers its own values and resets on its own, and you are only offered the properties that surface actually uses — a slider that does nothing is worse than no slider."
      ],
      yue: [
        "逐個表面單獨改樣，連每一個分頁都可以自己改。每個元件有自己嘅儲存值，可以單獨還原；而且只會俾你改嗰個表面真係用到嘅屬性。",
        "逐個表面單獨改樣，連每一個分頁都改得。每個元件有自己嘅儲存值，可以單獨還原；只會俾你改嗰個表面真係用到嘅屬性。",
        "逐個表面單獨改樣，細到單一個分頁都得。每個元件記住自己嗰份、單獨還原，而且淨係俾你改嗰個表面真係用到嘅嘢 — 一條拉極都冇反應嘅滑桿，仲衰過冇。"
      ]
    },
    'settings.elements.pick': { en: ['Element'], yue: ['元件'] },
    'settings.elements.radius': { en: ['Corner radius'], yue: ['圓角'] },
    'settings.elements.spacing': { en: ['Spacing'], yue: ['間距'] },
    'settings.elements.color': { en: ['Text colour'], yue: ['文字顏色'] },
    'settings.elements.size': { en: ['Text size'], yue: ['文字大小'] },
    'settings.elements.font': {
      en: [
        "Font"
      ],
      yue: [
        "字型"
      ]
    },
    'settings.elements.weight': {
      en: [
        "Weight"
      ],
      yue: [
        "字重"
      ]
    },
    'settings.elements.reset': { en: ['Reset this element'], yue: ['還原呢個元件'] },
    'settings.element.tabstrip': { en: ['Tab strip'], yue: ['分頁列'] },
    'settings.element.tab': {
      en: [
        "Tab"
      ],
      yue: [
        "分頁"
      ]
    },
    'settings.element.cards': { en: ['Content cards'], yue: ['內容卡片'] },
    'settings.element.hero': { en: ['Hero headline'], yue: ['主標題'] },
    'settings.element.toasts': { en: ['Notifications'], yue: ['通知'] },
    'settings.notify.enabled': { en: ['Show notifications'], yue: ['顯示通知'] },
    'settings.notify.desc': {
      en: [
        "Corner toasts for actions you take. Errors and warnings stay until dismissed either way, and everything is kept in the notification centre.",
        "Corner toasts for actions you take. Errors and warnings stay until you dismiss them either way, and everything is kept in the notification centre.",
        "Corner toasts for what you do. Errors and warnings ignore this switch and stay until you dismiss them — a message you need in order to act is not decoration — and everything lands in the notification centre regardless."
      ],
      yue: [
        "你做嘢之後喺角落彈出嘅提示。錯誤同警告點都會留到你自己關咗佢，全部都會存入通知中心。",
        "你做完嘢喺角落彈出嘅提示。錯誤同警告點都要你自己關，全部都會入通知中心。",
        "你做完嘢角落彈出嘅提示。錯誤同警告唔理呢個掣，一定要你自己關 — 你要靠佢做決定嘅訊息唔係裝飾 — 而且乜都照入通知中心。"
      ]
    },
    'settings.reset': { en: ['Reset all settings'], yue: ['還原所有設定'] },
    'settings.reset.desc': {
      en: [
        'Deletes every preference this site has stored in this browser: language mode, both funny levels, theme, density, accent, fonts, per-element styling, tab order, pinning, tab grouping and the notification switch. This cannot be undone, and it does not touch anything outside this site.',
        'Deletes every preference this site has stored in this browser — language mode, both funny levels, theme, density, accent, fonts, per-element styling, tab order, pinning, tab grouping and the notification switch. It cannot be undone, and it touches nothing outside this site.',
        'Wipes every preference this site keeps in this browser: language mode, both funny levels, theme, density, accent, fonts, per-element styling, tab order, pinning, tab grouping and the notification switch. No undo, and nothing outside this site is touched.',
        'Wipes the lot — language mode, both funny levels, theme, density, accent, fonts, per-element styling, tab order, pinning, tab grouping and the notification switch. There is no undo. Nothing outside this site is touched.',
        'Wipes the lot: language mode, both funny levels, theme, density, accent, fonts, per-element styling, tab order, pinning, tab grouping and the notification switch. There is no undo button, no second thoughts, and nothing outside this site is touched.'
      ],
      yue: [
        '會刪除本站存喺呢部瀏覽器嘅所有偏好：語言模式、兩條搞笑滑桿、主題、密度、重點色、字型、個別元件樣式、分頁次序、釘住狀態、分頁分組同通知開關。無法復原，亦唔會影響本站以外任何嘢。',
        '會刪除本站存喺呢部瀏覽器嘅所有偏好 — 語言模式、兩條搞笑滑桿、主題、密度、重點色、字型、個別元件樣式、分頁次序、釘住、分頁分組同通知開關。無法復原，本站以外嘅嘢一律唔碰。',
        '會清走本站喺呢部瀏覽器嘅所有偏好：語言模式、兩條搞笑滑桿、主題、密度、重點色、字型、元件樣式、分頁次序、釘住、分頁分組同通知開關。冇得返轉頭，本站以外嘢一律唔郁。',
        '一次過清走晒 — 語言模式、兩條搞笑滑桿、主題、密度、重點色、字型、元件樣式、分頁次序、釘住、分頁分組、通知開關。冇得返轉頭。本站以外嘅嘢一律唔郁。',
        '一次過清走晒：語言模式、兩條搞笑滑桿、主題、密度、重點色、字型、元件樣式、分頁次序、釘住、分頁分組同通知開關。冇 undo、冇後悔藥，本站以外嘅嘢一條毛都唔會碰。'
      ]
    },
    'settings.reset.confirm': { en: ['Delete stored settings'], yue: ['刪除已儲存設定'] },
    'settings.reset.cancel': { en: ['Keep them'], yue: ['保留'] },
    'settings.storage.blocked': {
      en: [
        'This browser is blocking local storage, so settings apply now but will not survive a reload. Everything else on the page works normally.',
        'This browser is blocking local storage, so your settings apply now but will not survive a reload. Everything else works normally.',
        'Local storage is blocked here, so your settings apply right now but will be gone after a reload. Nothing else is affected.',
        'Local storage is blocked in this browser, so settings apply now and vanish on reload. Nothing else is affected — it is a storage permission, not a bug in the page.',
        'Local storage is bolted shut in this browser, so your settings apply right now and evaporate on reload. Nothing else is affected — that is a storage permission, not the page misbehaving.'
      ],
      yue: [
        '呢部瀏覽器封鎖咗本機儲存，所以設定即刻生效，但重新載入之後就唔會留低。其他功能一切正常。',
        '呢部瀏覽器封鎖咗本機儲存，設定即刻生效，但重新載入就唔見咗。其他功能一切正常。',
        '呢度嘅本機儲存被封鎖，設定即刻生效但 reload 之後會冇咗。其他嘢冇受影響。',
        '呢部瀏覽器封鎖咗本機儲存，設定即刻生效、reload 即刻蒸發。其他嘢冇受影響 — 呢個係儲存權限問題，唔係版面壞咗。',
        '呢部瀏覽器將本機儲存封到實一實，設定即刻生效、一 reload 即刻蒸發。其他嘢冇受影響 — 係儲存權限問題，唔係版面出事。'
      ]
    },

    /* ------------------------------------------------------- notifications */
    'notify.saved': {
      en: ['Setting saved: {name}', 'Setting saved: {name}', 'Saved: {name}', 'Noted: {name}', 'Noted and filed: {name}'],
      yue: ['已儲存設定：{name}', '已儲存設定：{name}', '已儲存：{name}', '記低咗：{name}', '記低咗，仲入咗檔：{name}']
    },
    'notify.reset.done': {
      en: [
        'All stored settings were deleted and the defaults are back.',
        'All stored settings were deleted and the defaults are back.',
        'Every stored setting is gone and the defaults are back. Clean slate.',
        'Every stored setting is gone and the defaults are back. Clean slate, no leftovers.',
        'Every stored setting has been shown the door and the defaults have moved back in. Clean slate, no leftovers.'
      ],
      yue: [
        '所有已儲存設定已刪除，回復預設值。',
        '所有已儲存設定已刪除，回復預設值。',
        '所有儲存設定已經清走，預設值返晒嚟。乾乾淨淨。',
        '所有儲存設定清走晒，預設值搬返入嚟。乾乾淨淨，冇手尾。',
        '所有儲存設定被請出門口，預設值搬返晒入嚟。乾乾淨淨，一條手尾都冇。'
      ]
    },
    'notify.copied': {
      en: ['Copied to the clipboard.', 'Copied to the clipboard.', 'Copied — it is on your clipboard.', 'Copied. Go on, paste it.', 'Copied. Your clipboard is now holding it hostage.'],
      yue: ['已複製到剪貼簿。', '已複製到剪貼簿。', '複製咗喇，喺你剪貼簿度。', '複製咗，貼落去啦。', '複製咗，你個剪貼簿而家扣起咗佢。']
    },
    'notify.copyfailed': {
      en: [
        'The browser refused clipboard access, so nothing was copied. The text is selected instead — press Ctrl+C.',
        'The browser refused clipboard access, so nothing was copied. The text is selected for you — press Ctrl+C.',
        'The browser said no to clipboard access, so nothing was copied. The text is selected — Ctrl+C will finish the job.',
        'The browser slammed the clipboard shut, so nothing was copied. The text is selected — Ctrl+C finishes the job.',
        'The browser slammed the clipboard shut, so nothing was copied. The text is selected and waiting — Ctrl+C finishes the job by hand.'
      ],
      yue: [
        '瀏覽器拒絕存取剪貼簿，所以冇複製到。文字已經幫你選好，撳 Ctrl+C 就得。',
        '瀏覽器拒絕存取剪貼簿，冇複製到。文字已經選好，撳 Ctrl+C。',
        '瀏覽器唔俾掂剪貼簿，所以冇複製到。文字已經選好 — Ctrl+C 收尾。',
        '瀏覽器一手閂咗剪貼簿，所以冇複製到。文字已經選好 — Ctrl+C 幫你收尾。',
        '瀏覽器一手閂實剪貼簿，所以乜都冇複製到。文字已經選好喺度等 — Ctrl+C 自己動手收尾。'
      ]
    },
    'notify.exported': {
      en: ['Exported {count} release(s) as Markdown.', 'Exported {count} release(s) as Markdown.', '{count} release(s) exported as Markdown.', '{count} release(s) packed into Markdown.', '{count} release(s) packed into Markdown and sent to your downloads.'],
      yue: ['已將 {count} 個版本匯出成 Markdown。', '已將 {count} 個版本匯出成 Markdown。', '{count} 個版本已匯出成 Markdown。', '{count} 個版本打包成 Markdown。', '{count} 個版本打包成 Markdown，送咗去你嘅下載資料夾。']
    },
    'notify.tab.pinned': {
      en: [
        "Pinned {name}.",
        "Pinned {name}.",
        "{name} is pinned. It keeps its spot now."
      ],
      yue: [
        "已釘住「{name}」。",
        "釘咗「{name}」。",
        "「{name}」釘實咗，唔會走位。"
      ]
    },
    'notify.tab.unpinned': {
      en: [
        "Unpinned {name}.",
        "Unpinned {name}.",
        "{name} is free to move again."
      ],
      yue: [
        "已解除釘住「{name}」。",
        "「{name}」解除咗釘住。",
        "「{name}」拔咗釘，可以再郁。"
      ]
    },
    'notify.tab.reset': {
      en: [
        "Tab order and pinning restored to the defaults.",
        "Tab order, pinning and grouping are back to the defaults.",
        "Tab order, pinning and grouping are back to the defaults. Nothing else was touched."
      ],
      yue: [
        "分頁次序同釘住已回復預設。",
        "分頁次序、釘住同分組已回復預設。",
        "分頁次序、釘住、分組全部返晒預設。其他嘢一律冇郁。"
      ]
    },
    'notify.tone.disclosure': {
      en: [
        "This site writes its text at a tone level you control, separately for English and Cantonese. It applies to every message, including errors and warnings, and never changes what a message says has happened.",
        "This site writes its text at a tone level you control, separately for English and Cantonese. It applies to every message — errors and warnings included — and never changes what a message says has happened.",
        "Heads up: the tone of everything here is a setting you control, one slider per language. It styles every message, errors and warnings included, and never changes the facts in them.",
        "Heads up: the tone of everything here is yours to set, one slider per language. It styles every message — yes, including the ones telling you something went wrong — and never touches the facts inside them.",
        "Heads up: the tone of everything here is yours to set, one slider per language. It styles every message, including the ones delivering bad news, and never lays a finger on the facts inside them."
      ],
      yue: [
        "本站嘅文字語氣由你控制，英文同廣東話各自一條。所有訊息都受影響，包括錯誤同警告，但永遠唔會改變訊息講嘅事實。",
        "本站嘅文字語氣由你控制，英文同廣東話各自一條。所有訊息都計，錯誤同警告都有份，但事實永遠唔會被改動。",
        "講聲你知：呢度所有文字嘅語氣係你話事嘅設定，每種語言一條滑桿。所有訊息都受影響，錯誤警告都計，但入面嘅事實永遠唔變。",
        "講聲你知：呢度所有文字嘅語氣你話事，每種語言一條滑桿。連報壞消息嗰啲訊息都會跟住變語氣，但入面嘅事實一個字都唔會郁。",
        "講聲你知：呢度所有文字嘅語氣你話事，每種語言一條滑桿。連同你講衰嘢嗰啲訊息都會轉語氣，但入面嘅事實一條毛都唔會郁。"
      ]
    },
    'notify.tone.action': {
      en: [
        "Open settings"
      ],
      yue: [
        "開啟設定"
      ]
    },

    /* --------------------------------------------------------------- dimsum */
    'dimsum.badge': { en: ['Dim sum surprise'], yue: ['點心驚喜'] },
    'dimsum.line': {
      en: [
        'A one-in-ten visit. Today it is {dish}.',
        'A one-in-ten visit. Today it is {dish}.',
        'One visit in ten gets a dish. Yours is {dish}.',
        'One visit in ten gets a dish, and yours is {dish}. Enjoy.',
        'One visit in ten gets a dish, and the trolley stopped at yours: {dish}. Eat it before it goes cold.'
      ],
      yue: [
        '十分之一嘅機會。今次係{dish}。',
        '十分之一嘅機會。今次係{dish}。',
        '十次入面有一次有點心，你今次係{dish}。',
        '十次入面有一次有點心，你今次抽到{dish}。慢用。',
        '十次入面有一次有點心，架點心車啱啱停咗喺你度：{dish}。趁熱食啦。'
      ]
    },
    'dimsum.dismiss': { en: ['Dismiss'], yue: ['關閉'] },

    /* --------------------------------------------------------------- build */
    'build.heading': {
      en: ['How it is built', 'How it is built', 'How this thing was actually built'],
      yue: ['點樣砌出嚟', '點樣砌出嚟', '呢舊嘢實際係點砌出嚟']
    },
    'build.body': {
      en: [
        'A design imported from Claude, implemented as real code by orchestrating the Codex CLI, then verified against a runtime layout matrix.',
        'A design imported from Claude, implemented as real code by orchestrating the Codex CLI, then verified against a runtime layout matrix.',
        'Designed in Claude, coded by orchestrating the Codex CLI across git worktrees, then held to a runtime layout matrix that fails the build over a single clipped pixel.'
      ],
      yue: [
        '設計由 Claude 匯入，再指揮 Codex CLI 寫成真實程式碼，最後用執行期版面矩陣驗證。',
        '設計由 Claude 匯入，再指揮 Codex CLI 寫成真實程式碼，最後用執行期版面矩陣驗證。',
        '設計喺 Claude 度做，再指揮 Codex CLI 喺多個 git worktree 並行寫 code，最後交俾執行期版面矩陣審 — 差一個 pixel 都當 fail。'
      ]
    },
    'build.step1.title': { en: ['Imported the MD3 design'], yue: ['匯入 MD3 設計'] },
    'build.step1.body': {
      en: [
        "A full desktop-shell Material 3 design of the real Bambu Studio UI — nine screens, dialogs and tokens.",
        "A full desktop-shell Material 3 design of the real Bambu Studio UI — nine screens, dialogs and tokens.",
        "A whole desktop shell in Material 3, drawn against the real Bambu Studio UI — nine screens, the dialogs, and every token underneath."
      ],
      yue: [
        "一套完整嘅桌面 Material 3 設計，覆蓋真實 Bambu Studio 介面 — 九版畫面、對話框同 token。",
        "一套完整嘅桌面 Material 3 設計，照住真實 Bambu Studio 介面做 — 九版畫面、對話框同 token。",
        "成個桌面外殼用 Material 3 重新畫過，對住真實 Bambu Studio 介面 — 九版畫面、啲對話框，連底下每粒 token。"
      ]
    },
    'build.step2.title': { en: ['Tiny vanilla runtime'], yue: ['細細粒嘅原生執行環境'] },
    'build.step2.body': {
      en: [
        "A dependency-free engine reimplements the design’s template dialect with keyed patching that preserves focus and caret.",
        "A dependency-free engine reimplements the design’s template dialect with keyed patching that preserves focus and caret.",
        "A dependency-free engine reimplements the design’s own template dialect, patching by key so your focus and text caret survive a re-render."
      ],
      yue: [
        "一個零依賴引擎重新實作咗設計嘅樣板語法，用鍵值修補保住焦點同游標位置。",
        "一個零依賴引擎重新實作咗設計嘅樣板語法，用鍵值修補保住焦點同游標。",
        "一個零依賴引擎照住設計自己嗰套樣板語法重寫，用鍵值修補，所以重繪之後你個焦點同打字游標都仲喺原位。"
      ]
    },
    'build.step3.title': { en: ['Coded by the Codex CLI'], yue: ['由 Codex CLI 寫成'] },
    'build.step3.body': {
      en: [
        "Screens built in parallel across git worktrees, orchestrated agent by agent, then assembled and QA’d.",
        "Screens built in parallel across git worktrees, orchestrated agent by agent, then assembled and QA’d.",
        "Nine screens built at once, one agent per git worktree, then assembled and put through QA — parallelism with a merge conflict budget."
      ],
      yue: [
        "多個畫面喺 git worktree 並行開發，逐個代理指揮，之後合併同做 QA。",
        "多個畫面喺 git worktree 並行開發，逐個代理指揮，之後合併同做 QA。",
        "九版畫面一次過開工，一個 worktree 一個代理，之後合併再過 QA — 並行嘅代價就係要預埋合併衝突。"
      ]
    },
    'build.step4.title': { en: ['Checked at 555 layout cases'], yue: ['555 格版面測試'] },
    'build.step4.body': {
      en: [
        "156 landing cases — thirteen widths by four display scales by three language modes — plus 396 that activate every tab and 3 compact corner-surface cases, all driven in a real browser. One clipped element, one undersized control or one empty panel fails the deploy.",
        "156 landing cases — thirteen widths by four display scales by three language modes — plus 396 that activate every tab and 3 compact corner-surface cases, all driven in a real browser. One clipped element, one undersized control or one empty panel fails the deploy.",
        "156 landing cases — thirteen widths, four display scales, three language modes — plus 396 that press every tab and 3 compact corner-surface cases, all in a real browser. One clipped element, one undersized control, one empty panel, and the deploy does not happen."
      ],
      yue: [
        "156 格首頁測試 — 十三種闊度 × 四種顯示比例 × 三種語言模式 — 再加 396 格逐個分頁㩒一次同 3 格窄畫面角落疊卡測試，全部喺真實瀏覽器行。一個元件切字、一個掣細過標準、一版空白，就當部署失敗。",
        "156 格首頁測試 — 十三種闊度 × 四種顯示比例 × 三種語言模式 — 再加 396 格逐個分頁㩒一次同 3 格窄畫面角落疊卡測試，全部喺真實瀏覽器行。一個元件切字、一個掣細過標準、一版空白，就當部署失敗。",
        "156 格首頁 — 十三種闊度、四種比例、三種語言 — 再加 396 格逐個分頁㩒過同 3 格窄畫面角落疊卡，全部喺真瀏覽器行。有一個元件切字、一個掣細過標準、一版空白？咁就唔使部署喇。"
      ]
    },

    /* ------------------------------------------------------------ redesign */
    'tab.features': { en: ['Every feature'], yue: ['全部功能'] },
    'tab.docs': { en: ['Docs'], yue: ['文件'] },
    'tab.tools': { en: ['Tools'], yue: ['工具'] },
    'shell.palette': { en: ['Command palette, Ctrl+Shift+F'], yue: ['指令面板，Ctrl+Shift+F'] },
    'shell.access': { en: ['Accessibility tools'], yue: ['無障礙工具'] },
    'shell.info': { en: ['What this does'], yue: ['呢個係做乜'] },
    'hero.demo': { en: ['Live demo'], yue: ['即場示範'] },
    'hero.demo.body': { en: ['The interactive prototype runs in your browser, with no install and no account. Every screen, every setting and every language mode is the same as the Windows app.', 'The interactive prototype runs right here in your browser: no install, no account, no waiting. Every screen, setting and language mode is the same as the Windows app, so you can poke at everything first.'], yue: ['互動原型直接喺你個瀏覽器行，唔使安裝、唔使帳戶。每一版畫面、每一個設定、每一種語言模式都同 Windows 版一樣。', '互動原型即刻喺你個瀏覽器度行，唔使裝、唔使帳戶、唔使等。畫面、設定、語言模式全部同 Windows 版一樣，想撳咩先撳咩。'] },
    'hero.toolpath': { en: ['Toolpaths drawing in real time, as the printer reports them'], yue: ['打印路徑即時畫出嚟，跟住打印機嘅回報'] },
    'overview.features.heading': { en: ['Everything the app can do'], yue: ['呢個應用做到嘅嘢'] },
    'overview.features.body': { en: ['Sixteen features built into this fork, each with its own article, its own picture and its own place in the Windows app.', 'Sixteen features built into this fork. Each one has its own article, its own picture and its own front door in the Windows app, so nothing is hidden behind a menu you have to guess.'], yue: ['呢個分支內置十六項功能，每項都有自己嘅文章、自己嘅圖同喺 Windows 版入面嘅位置。', '呢個分支內置十六項功能，每項都有自己嘅文章、自己嘅圖、喺 Windows 版入面嘅大門口，唔使估邊個選單藏住。'] },
    'overview.features.all': { en: ['See every feature'], yue: ['睇晒全部功能'] },
    'features.heading': { en: ['Every feature'], yue: ['全部功能'] },
    'features.body': { en: ['Each card opens the matching article in the Docs tab, in the language you chose. The same features are in the Windows app under Local tools, the menus and the Every feature page.', 'Each card opens its article in the Docs tab, in whichever language you chose. The very same features sit in the Windows app under Local tools, the menus and the Every feature page, so what you read here is what you get there.'], yue: ['每張卡都會喺「文件」分頁開返相應文章，用你揀嘅語言。Windows 版入面嘅本機工具、選單同「全部功能」頁都有同一批功能。', '每張卡撳落去就喺「文件」分頁開返篇文，用你揀嘅語言。Windows 版嘅本機工具、選單同「全部功能」頁都係同一批功能，呢度睇到嘅嘢嗰邊就有。'] },
    'features.read': { en: ['Read the article'], yue: ['睇文章'] },
    'features.inapp': { en: ['In the app'], yue: ['喺應用入面'] },
    'feature.localtools': { en: ['Local tools'], yue: ['本機工具'] },
    'feature.localtools.body': { en: ['One tab for every utility: live charts, the Base64 toolkit, the drawing board, virtual disks and local servers, each with its own page and a summary of what it is doing.', 'One tab, every utility: live charts, the Base64 toolkit, the drawing board, virtual disks and local servers, each with its own page and a line saying what it is up to.'], yue: ['一個分頁放晒所有工具：即時圖表、Base64 工具箱、畫板、虛擬磁碟同本機伺服器，每個都有自己嘅頁同一句狀態。', '一個分頁包晒所有工具：即時圖表、Base64 工具箱、畫板、虛擬磁碟、本機伺服器，個個有自己嘅頁，仲有一句話你知佢做緊乜。'] },
    'feature.livecharts': { en: ['Live charts'], yue: ['即時圖表'] },
    'feature.livecharts.body': { en: ['Nozzle, bed and chamber temperatures, AMS humidity and the part cooling fan as the printer reports them: line or candles, a crosshair, a momentum arrow, pause and CSV.', 'Nozzle, bed, chamber, AMS humidity and the part fan exactly as the printer sends them: line or candles, a crosshair, a momentum arrow, pause, and CSV when you want to keep it.'], yue: ['噴嘴、熱床、機箱溫度、AMS 濕度同零件風扇，跟住打印機嘅回報：線圖或陰陽燭、十字線、動量箭嘴、暫停同 CSV。', '噴嘴、熱床、機箱、AMS 濕度同零件風扇，打印機報幾多就畫幾多：線圖或陰陽燭、十字線、動量箭嘴、暫停，想留低就出 CSV。'] },
    'feature.elementlocks': { en: ['Element locks'], yue: ['元素鎖'] },
    'feature.elementlocks.body': { en: ['Lock an ink row or an object. A locked row keeps its number, a locked object stays out of the selection, is arranged around and stops Delete all.', 'Lock an ink row or an object and it stays put: the row keeps its number, the object stays out of the selection, Arrange goes around it and Delete all stops at it.'], yue: ['鎖住一行墨或者一件物件：鎖住嘅行保留號碼，鎖住嘅物件唔會被選中、排列會避開佢，「全部刪除」亦會停低。', '鎖住一行墨或一件物件，佢就唔郁：行號唔變、物件唔會被選中、排列會繞過佢，「全部刪除」見到佢就停。'] },
    'feature.attention': { en: ['Attention modes'], yue: ['專注模式'] },
    'feature.attention.body': { en: ['Focus, low stimulation, one thing at a time and a next action, chosen per session, so notifications arrive the way you can take them.', 'Focus, low stimulation, one thing at a time and a next action, chosen per session, so notifications land the way you can actually take them.'], yue: ['專注、低刺激、一次一件事同下一步，逐次揀，等通知用你接受到嘅方式出現。', '專注、低刺激、一次一件、下一步，逐次揀，等啲通知用你食得落嘅方式嚟。'] },
    'feature.drawingboard': { en: ['Drawing board'], yue: ['畫板'] },
    'feature.drawingboard.body': { en: ['Sketch over the plate with layers, shapes and text, then export the drawing as SVG or stamp it onto a model face.', 'Sketch over the plate with layers, shapes and text, then export it as SVG or stamp it straight onto a model face.'], yue: ['喺打印板上面畫草圖，有圖層、形狀同文字，再匯出 SVG 或者印落模型表面。', '喺打印板上面畫，有圖層、形狀、文字，畫完出 SVG 或者直接印落模型面。'] },
    'feature.virtualdisks': { en: ['Virtual disks'], yue: ['虛擬磁碟'] },
    'feature.virtualdisks.body': { en: ['Mount a project folder as a disk letter so other tools can read and write it, with the mount state shown in Local tools.', 'Mount a project folder as a disk letter so other tools can read and write it; Local tools shows whether it is mounted.'], yue: ['將專案資料夾掛載成磁碟機代號，等其他工具讀寫，掛載狀態喺本機工具顯示。', '將專案資料夾掛成一個磁碟機代號，其他工具就讀寫到，掛咗未本機工具有得睇。'] },
    'feature.minecraft': { en: ['Minecraft servers'], yue: ['Minecraft 伺服器'] },
    'feature.minecraft.body': { en: ['Run a local server from the Local tools tab, watch its log and players, and stop it cleanly.', 'Run a local server from Local tools, watch its log and its players, and stop it cleanly when you are done.'], yue: ['喺本機工具開一個本機伺服器，睇記錄同玩家，用完乾淨咁停。', '喺本機工具開本機伺服器，睇住記錄同玩家，玩完乾乾淨淨停。'] },
    'feature.extensions': { en: ['Extensions'], yue: ['擴充功能'] },
    'feature.extensions.body': { en: ['Out-of-process extensions with a versioned manifest, declared permissions you consent to, time and size limits and a searchable manager.', 'Out-of-process extensions with a versioned manifest, permissions you say yes to, time and size limits and a manager you can search.'], yue: ['獨立進程嘅擴充功能：有版本嘅清單、要你同意嘅權限、時間同大小限制，仲有可搜尋嘅管理員。', '擴充功能喺獨立進程行：有版本清單、權限要你點頭、有時間同大小上限，管理員仲搜尋到。'] },
    'feature.base64': { en: ['Base64 toolkit'], yue: ['Base64 工具箱'] },
    'feature.base64.body': { en: ['Encode and decode text and files, preview images and PDFs, keep a history, all in the app and on this page.', 'Encode and decode text and files, preview images and PDFs, keep a history, in the app and right here on this page.'], yue: ['編碼同解碼文字同檔案、預覽圖片同 PDF、保留記錄，應用入面同呢頁都用得。', '文字同檔案編碼解碼、預覽圖片同 PDF、留低記錄，應用入面得，呢頁都得。'] },
    'feature.wizard': { en: ['Setup wizard'], yue: ['設定精靈'] },
    'feature.wizard.body': { en: ['A first run with real steps: language, printer, ink, appearance. Back and Next, save and resume, optional steps you can skip.', 'A first run with real steps: language, printer, ink, appearance. Back and Next, save and resume, and optional steps you can simply skip.'], yue: ['首次運行有真正步驟：語言、打印機、墨、外觀。可以返回同下一步、儲存再繼續、可選步驟跳得過。', '首次運行真係一步一步：語言、打印機、墨、外觀。返回、下一步、儲存再嚟過，可選嘅步驟跳咗佢。'] },
    'feature.preferences': { en: ['Preferences'], yue: ['偏好設定'] },
    'feature.preferences.body': { en: ['Twelve sections, a settings search with the regex builder, scheduled settings and a right-click menu on every row.', 'Twelve sections, a settings search with the regex builder beside it, scheduled settings and a right-click menu on every row.'], yue: ['十二個分區、設定搜尋連正規表達式產生器、設定時間表，每一行都有右鍵選單。', '十二個分區、搜尋設定旁邊有正規表達式產生器、設定時間表，逐行都有右鍵選單。'] },
    'feature.everyfeature': { en: ['Every feature page'], yue: ['全部功能頁'] },
    'feature.everyfeature.body': { en: ['A searchable catalogue of everything the app can do, each entry opening the exact control or command.', 'A searchable catalogue of everything the app can do, and every entry opens the exact control or command.'], yue: ['一個可搜尋嘅目錄，列晒應用做到嘅嘢，每項都直接開返嗰個控制項或指令。', '搜尋得到嘅目錄，應用做到嘅全部喺度，逐項撳落去就係嗰個控制項或指令。'] },
    'feature.languages': { en: ['Cantonese and bilingual'], yue: ['廣東話同雙語'] },
    'feature.languages.body': { en: ['English, Hong Kong Cantonese or both at once, with five funny levels per language that change the voice and never the facts.', 'English, Hong Kong Cantonese or both at once, with five funny levels per language that change the voice and never, ever the facts.'], yue: ['英文、香港廣東話或者兩樣同時，每種語言五級搞笑程度，只改語氣，唔改事實。', '英文、香港廣東話或者一齊嚟，每種語言五級搞笑，改聲唔改事實。'] },
    'feature.dimsum': { en: ['Dim sum surprise'], yue: ['點心驚喜'] },
    'feature.dimsum.body': { en: ['Every release carries a dim sum name, and one visit in ten shows a dish from the public catalog.', 'Every release carries a dim sum name, and one visit in ten serves a dish from the public catalog.'], yue: ['每個版本都有個點心名，十次有一次會送上公開目錄入面嘅一碟點心。', '每個版本都有點心名，十次有一次會上一碟公開目錄嘅點心。'] },
    'feature.multislice': { en: ['Multi-slice'], yue: ['多重切片'] },
    'feature.multislice.body': { en: ['Slice several plates and settings in one run and compare the results side by side.', 'Slice several plates and settings in one go and compare the results side by side.'], yue: ['一次過切幾塊板、幾套設定，並排比較結果。', '一口氣切幾塊板、幾套設定，結果並排比。'] },
    'feature.landrop': { en: ['LAN model drop'], yue: ['區域網路模型投放'] },
    'feature.landrop.body': { en: ['Drop a model from any device on the network and it lands on the plate, with the service version shown in Local tools.', 'Drop a model from any device on the network and it lands on the plate; Local tools shows the service version.'], yue: ['喺網絡任何裝置丟個模型過嚟，就落喺打印板上，服務版本喺本機工具顯示。', '網絡入面任何裝置丟個模型嚟，直接落板，服務版本本機工具有得睇。'] },
    'docs.heading': { en: ['Documentation'], yue: ['文件'] },
    'docs.body': { en: ['Every feature article and every wiki page, inside this site. Search them, build a regex beside the search, and read each one in English or Cantonese.', 'Every feature article and every wiki page, right inside this site. Search them, build a regex beside the search, and read each one in English or Cantonese.'], yue: ['每篇功能文章同每頁 wiki 都喺呢個網站入面。搜尋得、旁邊砌到正規表達式、每篇都有英文同廣東話。', '每篇功能文章、每頁 wiki 都喺呢度。搜尋、旁邊砌正規表達式、每篇英文廣東話任睇。'] },
    'docs.search': { en: ['Search the documentation'], yue: ['搜尋文件'] },
    'docs.tasks': { en: ['Start with a task'], yue: ['由一件事開始'] },
    'docs.areas': { en: ['Areas'], yue: ['範疇'] },
    'docs.results': { en: ['{n} articles match'], yue: ['{n} 篇文章符合'] },
    'docs.empty': { en: ['No article matches. Try fewer words, or clear the search.', 'No article matches. Try fewer words, or clear the search; the articles did not go anywhere.'], yue: ['冇文章符合，試下少啲字，或者清除搜尋。', '冇文章符合，試少幾隻字，或者清除搜尋，啲文章冇走到。'] },
    'docs.unavailable': { en: ['The documentation bundle is not part of this preview. The published site carries every article; the source is in the repository under docs/features.', 'This preview was built without the documentation bundle. The published site carries every article, and the source sits in the repository under docs/features.'], yue: ['呢個預覽冇包含文件套件。已發佈網站有齊每篇文章，原始碼喺倉庫嘅 docs/features。', '呢個預覽砌嘅時候冇包文件套件。發佈咗嘅網站有齊每篇，原始碼喺倉庫 docs/features 度。'] },
    'docs.loading': { en: ['Loading the documentation'], yue: ['載入緊文件'] },
    'docs.readYue': { en: ['Read in Cantonese'], yue: ['睇廣東話版'] },
    'docs.readEn': { en: ['Read in English'], yue: ['睇英文版'] },
    'docs.noTwin': { en: ['This article has no Cantonese twin yet.', 'This article has no Cantonese twin yet; the English one is the whole story for now.'], yue: ['呢篇文章暫時未有廣東話版。', '呢篇暫時未有廣東話版，而家英文版就係全部。'] },
    'docs.readAloud': { en: ['Read aloud'], yue: ['朗讀'] },
    'docs.stopAloud': { en: ['Stop reading'], yue: ['停止朗讀'] },
    'docs.copyLink': { en: ['Copy link'], yue: ['複製連結'] },
    'docs.source': { en: ['Source on GitHub'], yue: ['GitHub 原始碼'] },
    'docs.pick': { en: ['Choose an article from the list, or search for one.', 'Choose an article from the list, or search for one; the reader is waiting.'], yue: ['喺清單揀一篇文章，或者搜尋一篇。', '喺清單揀篇文，或者搜一篇，閱讀器等緊你。'] },
    'docs.task.melody': { en: ['Listen to print melodies'], yue: ['試聽打印提示音'] },
    'melody.search': { en: ['Search tunes and alternate titles'], yue: ['搜尋歌名同別名'] },
    'docs.task.printer': { en: ['Set up a printer'], yue: ['設定打印機'] },
    'docs.task.lock': { en: ['Lock a row or an object'], yue: ['鎖住一行或一件物件'] },
    'docs.task.chart': { en: ['Chart the AMS humidity'], yue: ['畫 AMS 濕度圖'] },
    'docs.task.extension': { en: ['Write an extension'], yue: ['寫一個擴充功能'] },
    'docs.task.cantonese': { en: ['Switch to Cantonese'], yue: ['轉去廣東話'] },
    'docs.task.update': { en: ['Update the app'], yue: ['更新應用'] },
    'docs.area.wiki': { en: ['Wiki'], yue: ['Wiki'] },
    'tools.heading': { en: ['Tools'], yue: ['工具'] },
    'tools.body': { en: ['The same helpers the Windows app ships, working here in the browser: the command palette, the Base64 toolkit, accessibility tools and the animation settings.', 'The same helpers the Windows app ships, working right here in the browser: the command palette, the Base64 toolkit, accessibility tools and the animation settings.'], yue: ['Windows 版有嘅幫手，喺瀏覽器都用到：指令面板、Base64 工具箱、無障礙工具同動畫設定。', 'Windows 版嗰啲幫手，瀏覽器度照用：指令面板、Base64 工具箱、無障礙工具、動畫設定。'] },
    'palette.heading': { en: ['Command palette'], yue: ['指令面板'] },
    'palette.body': { en: ['Ctrl+Shift+F anywhere on this site. Type a tab, a setting, an article or a section; Enter runs it, Up and Down move, Esc closes. Settings show as live switches in the results.', 'Ctrl+Shift+F anywhere on this site. Type a tab, a setting, an article or a section; Enter runs it, Up and Down move, Esc closes. Settings appear as live switches right in the results, so you never leave the box.'], yue: ['喺呢個網站任何地方㩒 Ctrl+Shift+F。打分頁、設定、文章或者章節；Enter 執行，上下鍵移動，Esc 關閉。設定會以即時開關喺結果顯示。', '網站任何位置㩒 Ctrl+Shift+F。打分頁、設定、文章、章節；Enter 做嘢，上下鍵行，Esc 走人。設定直接喺結果度變成即時開關，唔使離開個框。'] },
    'palette.open': { en: ['Open the palette'], yue: ['開啟面板'] },
    'palette.placeholder': { en: ['Type a command, a setting or an article'], yue: ['打指令、設定或者文章'] },
    'palette.empty': { en: ['Nothing matches. Try another word.', 'Nothing matches; try another word, the palette is not offended.'], yue: ['冇嘢符合，試下另一個字。', '冇嘢符合，試第二個字，個面板唔會嬲。'] },
    'palette.kind.tab': { en: ['Tab'], yue: ['分頁'] },
    'palette.kind.setting': { en: ['Setting'], yue: ['設定'] },
    'palette.kind.article': { en: ['Article'], yue: ['文章'] },
    'palette.kind.section': { en: ['Go to'], yue: ['前往'] },
    'palette.kind.feature': { en: ['Feature'], yue: ['功能'] },
    'base64.heading': { en: ['Base64 toolkit'], yue: ['Base64 工具箱'] },
    'base64.body': { en: ['Encode and decode text, or drop a file to encode it. Files stay in this browser; images and PDFs preview inline, anything else shows its size and type. The last ten results are kept in this browser.', 'Encode and decode text, or drop a file to encode it. Files never leave this browser; images and PDFs preview inline, anything else shows its size and type. The last ten results stay in this browser too.'], yue: ['編碼同解碼文字，或者拖個檔案入嚟編碼。檔案只留喺呢個瀏覽器；圖片同 PDF 會即場預覽，其他會顯示大小同類型。最近十次結果會留喺呢個瀏覽器。', '文字編碼解碼，或者拖個檔案嚟編碼。檔案唔會離開呢個瀏覽器；圖片同 PDF 即場預覽，其他就顯示大小同類型。最近十次結果都留喺度。'] },
    'base64.text': { en: ['Plain text'], yue: ['純文字'] },
    'base64.encoded': { en: ['Base64'], yue: ['Base64'] },
    'base64.encode': { en: ['Encode'], yue: ['編碼'] },
    'base64.decode': { en: ['Decode'], yue: ['解碼'] },
    'base64.urlsafe': { en: ['URL safe'], yue: ['URL 安全'] },
    'base64.copy': { en: ['Copy result'], yue: ['複製結果'] },
    'base64.file': { en: ['Choose a file to encode'], yue: ['揀個檔案嚟編碼'] },
    'base64.history': { en: ['History'], yue: ['記錄'] },
    'base64.history.empty': { en: ['No results yet. Encode or decode something and it appears here.', 'No results yet. Encode or decode something and it shows up here, no ceremony.'], yue: ['仲未有結果，編碼或者解碼啲嘢就會出現喺度。', '仲未有結果，編或解啲嘢佢就會喺度出現，唔使拜神。'] },
    'base64.history.clear': { en: ['Clear history'], yue: ['清除記錄'] },
    'base64.invalid': { en: ['That is not valid Base64. Nothing was changed.', 'That is not valid Base64, so nothing was changed; the text is exactly as you left it.'], yue: ['呢個唔係有效嘅 Base64，冇改到任何嘢。', '呢個唔係有效嘅 Base64，所以乜都冇改，文字原封不動。'] },
    'base64.preview': { en: ['Preview'], yue: ['預覽'] },
    'base64.filefact': { en: ['{name}, {size}, {type}'], yue: ['{name}，{size}，{type}'] },
    'base64.toolarge': { en: ['That file is larger than 8 MB, so it was not read. Nothing was changed.', 'That file is over 8 MB, so it was not read and nothing was changed; a smaller one will go through.'], yue: ['呢個檔案大過 8 MB，所以冇讀取，冇改到任何嘢。', '呢個檔案大過 8 MB，所以冇讀，乜都冇改；細啲嘅就過到。'] },
    'access.heading': { en: ['Accessibility tools'], yue: ['無障礙工具'] },
    'access.body': { en: ['These apply to the whole site at once and are saved in this browser. Reduced motion settles the hero on one colour and shows every section at once; nothing is merely slowed down.', 'These apply to the whole site at once and are saved in this browser. Reduced motion settles the hero on one colour and shows every section at once, rather than just slowing the show down.'], yue: ['呢啲設定即時套用到成個網站，並儲存喺呢個瀏覽器。減少動態會令主圖停喺一種顏色，並一次過顯示所有章節，唔係淨係放慢。', '呢啲設定成個網站即刻生效，儲存喺呢個瀏覽器。減少動態會令主圖定喺一種顏色、所有章節一次過出晒，唔係齋放慢。'] },
    'access.textsize': { en: ['Text size'], yue: ['文字大小'] },
    'access.contrast': { en: ['High contrast'], yue: ['高對比'] },
    'access.motion': { en: ['Reduced motion'], yue: ['減少動態'] },
    'access.motion.system': { en: ['Follow the system'], yue: ['跟系統'] },
    'access.motion.on': { en: ['On'], yue: ['開'] },
    'access.motion.off': { en: ['Off'], yue: ['關'] },
    'access.focus': { en: ['Always show the focus ring'], yue: ['永遠顯示焦點框'] },
    'access.targets': { en: ['Larger targets'], yue: ['加大按鈕'] },
    'access.readaloud': { en: ['Read the page aloud'], yue: ['朗讀頁面'] },
    'access.readaloud.desc': { en: ['Uses the narrator in Settings with its voice and rate. Stops when you press it again or leave the tab.', 'Uses the narrator in Settings, voice and rate included. Press it again, or leave the tab, and it stops.'], yue: ['使用「設定」入面嘅旁白，連聲音同速度。再㩒一次或者離開分頁就會停。', '用「設定」嗰個旁白，聲音速度照用。再㩒或者走開個分頁就停。'] },
    'motion.heading': { en: ['Animation and transition'], yue: ['動畫同過場'] },
    'motion.body': { en: ['The same tab the Windows app has in its appearance editor. Saved in this browser; reduced motion overrides all of it.', 'The same tab the Windows app has in its appearance editor. Saved in this browser, and reduced motion overrides every bit of it.'], yue: ['同 Windows 版外觀編輯器入面一樣嘅分頁。儲存喺呢個瀏覽器；減少動態會覆蓋全部。', 'Windows 版外觀編輯器都有嘅分頁。儲存喺呢個瀏覽器，減少動態一開就全部讓路。'] },
    'motion.reveal': { en: ['Reveal duration'], yue: ['出現時間'] },
    'motion.reveal.desc': { en: ['How long each section takes to rise into view as you scroll, in milliseconds. 0 shows everything at once.', 'How long each section takes to rise into view as you scroll, in milliseconds. 0 means everything is simply there.'], yue: ['捲動時每個章節升上嚟要幾耐，以毫秒計。0 即係一次過全部顯示。', '捲動時每個章節升上嚟要幾耐，毫秒計。0 就係全部一早喺度。'] },
    'motion.tab': { en: ['Tab transition'], yue: ['分頁過場'] },
    'motion.tab.fade': { en: ['Cross fade'], yue: ['淡入淡出'] },
    'motion.tab.slide': { en: ['Slide'], yue: ['滑動'] },
    'motion.tab.none': { en: ['None'], yue: ['冇'] },
    'motion.hero': { en: ['Hero toolpaths draw themselves'], yue: ['主圖路徑自己畫'] },
    'motion.hover': { en: ['Cards lift on hover'], yue: ['卡片懸停時浮起'] },
    'motion.preview': { en: ['Preview reduced motion'], yue: ['預覽減少動態'] },
    'notify.motion.saved': { en: ['Animation settings saved in this browser.', 'Animation settings saved in this browser; the show goes on your way.'], yue: ['動畫設定已儲存喺呢個瀏覽器。', '動畫設定儲存咗喺呢個瀏覽器，個騷照你意思做。'] },
    'notify.access.saved': { en: ['Accessibility settings saved in this browser.', 'Accessibility settings saved in this browser, applied everywhere already.'], yue: ['無障礙設定已儲存喺呢個瀏覽器。', '無障礙設定儲存咗喺呢個瀏覽器，全部地方已經生效。'] },
    'notify.base64.copied': { en: ['The result was copied.', 'Copied. It is on your clipboard, ready to paste anywhere.'], yue: ['結果已複製。', '複製咗，喺剪貼簿度，隨便貼。'] },
    'notify.docs.linkcopied': { en: ['The article link was copied.', 'Article link copied; paste it and the reader opens on this article.'], yue: ['文章連結已複製。', '文章連結複製咗，貼出去就會開返呢篇。'] },

    'hud.title': { en: ['Demo print'], yue: ['示範打印'] },
    'hud.layer': { en: ['Layer {n} of {total}'], yue: ['第 {n} 層，共 {total} 層'] },
    'hud.nozzle': { en: ['Nozzle'], yue: ['噴嘴'] },
    'hud.bed': { en: ['Bed'], yue: ['熱床'] },
    'hud.fan': { en: ['Fan'], yue: ['風扇'] },
    'hud.hint': { en: ['An animation of the live charts, not a real printer.', 'An animation of the live charts, not a real printer; the real ones are in the app.'], yue: ['呢個係即時圖表嘅動畫，唔係真打印機。', '呢個係即時圖表嘅動畫，唔係真打印機；真嗰啲喺應用入面。'] },
    'rail.heading': { en: ['Sixteen features, one window'], yue: ['十六項功能，一個視窗'] },

    /* -------------------------------------------------------------- footer */
    'footer.launch': { en: ['Launch app'], yue: ['開啟應用'] },
    'footer.source': { en: ['Source'], yue: ['原始碼'] },
    'footer.downloads': { en: ['Downloads'], yue: ['下載'] },
    'footer.upstream': { en: ['Upstream project'], yue: ['上游專案'] },
    'footer.disclaimer': {
      en: ['An independent, open-source Material Design 3 concept redesign built on a fork of the open-source Bambu Studio project. Not affiliated with, authorized by, or endorsed by Bambu Lab. “Bambu Studio”, “Bambu Lab” and related names are trademarks of their respective owners; they are used here only to describe the software being restyled. “Material Design”, “Material You” and “Roboto” are trademarks of Google LLC.'],
      yue: ['呢個係一個獨立、開源嘅 Material Design 3 概念重新設計，建基於開源 Bambu Studio 專案嘅分支。同 Bambu Lab 冇任何從屬、授權或者背書關係。「Bambu Studio」、「Bambu Lab」及相關名稱屬各自擁有人嘅商標，喺呢度只用嚟描述被重新設計嘅軟件。「Material Design」、「Material You」同「Roboto」係 Google LLC 嘅商標。']
    }
  };

  global.BAMBU_SITE_COPY = {
    levels: 5,
    entries: copy
  };
})(typeof window !== 'undefined' ? window : globalThis);
