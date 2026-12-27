const $ = (s, r = document) => r.querySelector(s);
const $$ = (s, r = document) => [...r.querySelectorAll(s)];

// 深色模式切換（記在這台瀏覽器）
$('#theme-btn')?.addEventListener('click', () => {
  const root = document.documentElement;
  const dark = root.dataset.theme ? root.dataset.theme === 'dark' : matchMedia('(prefers-color-scheme: dark)').matches;
  root.dataset.theme = dark ? 'light' : 'dark';
  try { localStorage.setItem('theme', root.dataset.theme); } catch {}
});

// 手機選單
const menuOpen = () => $('#nav-links')?.classList.contains('open');
function closeMenu() {
  if (!menuOpen()) return;
  $('#nav-links').classList.remove('open');
  $('#menu-btn')?.setAttribute('aria-expanded', 'false');
}
$('#menu-btn')?.addEventListener('click', e => {
  const open = $('#nav-links').classList.toggle('open');
  e.currentTarget.setAttribute('aria-expanded', String(open));
  menuY = scrollY;
});
// 選單打開時，在選單外面點一下或上下滑動就收起來
let menuY = 0, touchY = null;
document.addEventListener('pointerdown', e => { if (menuOpen() && !$('#nav').contains(e.target)) closeMenu(); });
document.addEventListener('touchstart', e => { touchY = $('#nav').contains(e.target) ? null : e.touches[0].clientY; }, { passive: true });
document.addEventListener('touchmove', e => { if (touchY !== null && Math.abs(e.touches[0].clientY - touchY) > 8) closeMenu(); }, { passive: true });

// 影片系列：滑鼠移過去會打開（CSS）；點一下或用鍵盤也能開關
const drop = $('.nav-drop'), dropBtn = $('#nav-series');
const setDrop = open => { drop.classList.toggle('open', open); dropBtn.setAttribute('aria-expanded', String(open)); };
dropBtn?.addEventListener('click', () => setDrop(!drop.classList.contains('open')));
document.addEventListener('click', e => { if (drop && !drop.contains(e.target)) setDrop(false); });
drop?.addEventListener('keydown', e => { if (e.key === 'Escape') { setDrop(false); dropBtn.focus(); } });
$$('.nav-sub a').forEach(a => a.addEventListener('click', () => { setDrop(false); a.blur(); }));

// 往下捲時藏起導覽列，往上捲再出現
let lastY = scrollY;
addEventListener('scroll', () => {
  const y = scrollY;
  if (menuOpen() && Math.abs(y - menuY) > 30) closeMenu();   // 頁面捲動了也收起選單
  const hide = y > lastY && y > 200 && !menuOpen();
  if (hide && drop) setDrop(false);
  $('#nav')?.classList.toggle('hide', hide);
  document.documentElement.classList.toggle('nav-hide', hide);   // 手機版目錄列要跟著往上靠
  lastY = y;
}, { passive: true });

// 首頁：依網址 #系列 或 #tag:標籤 篩選，再用 ?page=N 分頁（一頁 10 篇）
const PER_PAGE = 10;
const curPage = () => Math.max(1, parseInt(new URLSearchParams(location.search).get('page'), 10) || 1);
function gotoPage(n) {
  const u = new URL(location.href);
  if (n > 1) u.searchParams.set('page', n); else u.searchParams.delete('page');
  history.pushState(null, '', u);
  applyFilter(true);
}
function applyFilter(fromPager) {
  const posts = $$('.post');
  if (!posts.length) return;
  const key = decodeURIComponent(location.hash.slice(1));
  const isTag = key.startsWith('tag:'), val = isTag ? key.slice(4) : key;
  const valid = val && val !== 'categories' && posts.some(p => (isTag ? p.dataset.tags.split('|') : [p.dataset.series]).includes(val));
  const match = posts.filter(p => !valid || (isTag ? p.dataset.tags.split('|').includes(val) : p.dataset.series === val));
  const pages = Math.max(1, Math.ceil(match.length / PER_PAGE));
  const page = Math.min(curPage(), pages);
  const shown = match.slice((page - 1) * PER_PAGE, page * PER_PAGE);
  posts.forEach(p => { p.hidden = !shown.includes(p); });
  // 重新左右交錯
  shown.forEach((p, i) => { p.classList.toggle('left', i % 2 === 0); p.classList.toggle('right', i % 2 === 1); });
  const pager = $('#pager');
  if (pager) {
    const btn = (n, txt, aria) => `<button type="button" data-page="${n}"${aria ? ` class="arrow" aria-label="${aria}"` : n === page ? ' aria-current="page"' : ''}>${txt}</button>`;
    pager.innerHTML = (page > 1 ? btn(page - 1, '‹', '上一頁') : '')
      + Array.from({ length: pages }, (_, i) => btn(i + 1, i + 1)).join('')
      + (page < pages ? btn(page + 1, '›', '下一頁') : '');
    $$('button', pager).forEach(b => b.addEventListener('click', () => gotoPage(+b.dataset.page)));
  }
  const head = $('#cat-head');
  head.hidden = !valid;
  if (valid) { $('#cat-title').textContent = (isTag ? '# ' : '') + val; $('#cat-count').textContent = `${match.length} 支影片`; }
  $$('.side-nav a').forEach(a => a.classList.toggle('on', valid ? a.dataset.seriesLink === val : a.getAttribute('href') === 'index.html'));
  const inSeries = valid && !isTag;                     // 導覽列：看某個系列時亮「影片系列」，否則亮「首頁」
  $$('#nav-links [data-nav]').forEach(a => a.classList.toggle('on', a.dataset.nav === (inSeries ? 'series' : 'home')));
  if (fromPager === true) (valid ? head : $('.posts')).scrollIntoView({ behavior: 'smooth', block: 'start' });
  else if (valid) head.scrollIntoView({ behavior: 'smooth', block: 'start' });
  $('#nav-links')?.classList.remove('open');
}
// 換篩選條件就回到第 1 頁
addEventListener('hashchange', () => {
  const u = new URL(location.href);
  if (u.searchParams.has('page')) { u.searchParams.delete('page'); history.replaceState(null, '', u); }
  applyFilter();
});
addEventListener('popstate', () => applyFilter(true));
applyFilter();

// 程式碼分頁
function showTab(box, i) {
  $$('.tabs button', box).forEach(b => b.setAttribute('aria-selected', String(b.dataset.tab === String(i))));
  $$('.pane', box).forEach(p => { p.hidden = p.dataset.pane !== String(i); });
}
$$('.tabs button').forEach(b => b.addEventListener('click', () => showTab(b.closest('.code'), b.dataset.tab)));
$$('[data-goto-tab]').forEach(a => a.addEventListener('click', () => { const box = $('.code'); if (box) showTab(box, a.dataset.gotoTab); }));

// 複製按鈕
$$('.copy').forEach(b => b.addEventListener('click', async () => {
  const txt = b.closest('.pane').querySelector('code').textContent;
  try { await navigator.clipboard.writeText(txt); b.textContent = '已複製！'; }
  catch {
    try {
      const ta = document.createElement('textarea');
      ta.value = txt; ta.style.cssText = 'position:fixed;opacity:0';
      document.body.appendChild(ta); ta.select();
      b.textContent = document.execCommand('copy') ? '已複製！' : '複製失敗';
      ta.remove();
    } catch { b.textContent = '複製失敗'; }
  }
  clearTimeout(b._t);
  b._t = setTimeout(() => { b.textContent = '複製'; }, 1500);
}));

// 熱力圖在窄螢幕要捲動時，預設顯示最近的日期
$$('.heat-scroll').forEach(el => { el.scrollLeft = el.scrollWidth; });
// 點熱力圖格子：顯示當天發佈的影片（再點一次收起）
$$('.heat-grid i').forEach(cell => cell.addEventListener('click', () => {
  const day = cell.dataset.day, was = cell.classList.contains('sel');
  $$('.heat-grid i.sel').forEach(c => c.classList.remove('sel'));
  $$('.heat-day').forEach(p => { p.hidden = true; });
  if (was) return;
  cell.classList.add('sel');
  const panel = $(`.heat-day[data-day="${day}"]`);
  if (panel) panel.hidden = false;
  else { const none = $('.heat-none'); $('span', none).textContent = day.replace(/-/g, '/'); none.hidden = false; }
}));

// 目錄：捲動時標出目前段落（桌機左邊的目錄和手機上方的目錄列一起更新）
const tocLinks = $$('.toc li:not(.sub) a, .toc-m a');
if (tocLinks.length) {
  const ids = [...new Set(tocLinks.map(a => a.getAttribute('href').slice(1)))];
  const secs = ids.map(id => document.getElementById(id)).filter(Boolean);
  let now = null, queued = false;
  const update = () => {
    queued = false;
    const atEnd = innerHeight + scrollY >= document.documentElement.scrollHeight - 4;
    // 目前段落 = 已經捲過畫面上方 1/4 的最後一段；捲到底就是最後一段
    const cur = atEnd ? secs.at(-1) : secs.filter(s => s.getBoundingClientRect().top <= innerHeight / 4).at(-1);
    const id = cur?.id ?? null;
    if (id === now) return;
    now = id;
    tocLinks.forEach(a => {
      const on = a.getAttribute('href') === '#' + id;
      a.classList.toggle('on', on);
      const bar = on && a.closest('.toc-m');   // 手機：把目前的按鈕捲到看得見的地方
      if (bar) bar.scrollTo({ left: a.offsetLeft - (bar.clientWidth - a.offsetWidth) / 2, behavior: 'smooth' });
    });
  };
  const queue = () => { if (!queued) { queued = true; requestAnimationFrame(update); } };
  addEventListener('scroll', queue, { passive: true });
  addEventListener('resize', queue);
  update();
}

// 影片章節：在頁面裡的播放器跳到那一段；網址加 ?t=秒數 也會從那裡開始
const player = $('#player');
if (player) {
  const base = player.src;
  let ready = false;                                    // 播放器可以接收指令了沒
  const load = (t, play) => { ready = false; player.loading = 'eager'; player.src = `${base}?start=${t}${play ? '&autoplay=1' : ''}&enablejsapi=1`; };
  const send = (func, args = []) => player.contentWindow.postMessage(JSON.stringify({ event: 'command', func, args }), '*');
  player.addEventListener('load', () => { ready = player.src.includes('enablejsapi=1'); });
  $$('.chaps a').forEach(a => a.addEventListener('click', e => {
    if (e.ctrlKey || e.metaKey || e.shiftKey) return;   // 想開新分頁就讓它開
    e.preventDefault();
    const t = +a.dataset.t;
    if (ready) { send('seekTo', [t, true]); send('playVideo'); } else load(t, true);
    $$('.chaps a').forEach(x => x.classList.toggle('on', x === a));
    const box = player.getBoundingClientRect();         // 影片不在畫面裡才捲回去
    if (box.top < 60 || box.bottom > innerHeight) $('#video').scrollIntoView({ behavior: 'smooth', block: 'start' });
  }));
  const t0 = parseInt(new URLSearchParams(location.search).get('t'), 10);
  if (t0 > 0) load(t0, false);
}

// ---- 學習紀錄（存在 localStorage，不會傳到任何地方） ----
const PKEY = 'lc-progress';                             // { 題號: 'done' | 'review' }
const readProg = () => { try { const o = JSON.parse(localStorage.getItem(PKEY)); return o && typeof o === 'object' ? o : {}; } catch { return {}; } };
let prog = readProg();
const progHooks = [];                                   // 紀錄改變時要更新的東西
const showProg = () => progHooks.forEach(f => f());
function setProg(n, v) {
  prog = readProg();                                    // 先讀最新的，避免蓋掉別的分頁剛存的
  if (v) prog[n] = v; else delete prog[n];
  try { localStorage.setItem(PKEY, JSON.stringify(prog)); } catch {}
  showProg();
}
addEventListener('storage', e => { if (e.key === PKEY || e.key === null) { prog = readProg(); showProg(); } });
addEventListener('pageshow', e => { if (e.persisted) { prog = readProg(); showProg(); } });   // 按上一頁回來時也更新

const SVG = d => `<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="3" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">${d}</svg>`;
const ST = {
  done: { name: '已完成', next: 'review', tip: '再點一下改成要複習', svg: SVG('<path d="M5 12.5l4.5 4.5L19 7.5"/>') },
  review: { name: '要複習', next: '', tip: '再點一下清除', svg: SVG('<path d="M19 12a7 7 0 1 1-2.2-5.1"/><path d="M19 3.5V8h-4.5"/>') },
  '': { name: '還沒做', next: 'done', tip: '點一下標成已完成', svg: '' },
};
// 清單前面的圓圈：還沒做 → 已完成 → 要複習 → 還沒做
$$('.st').forEach(b => {
  b.innerHTML = '<span></span>';
  b.addEventListener('click', () => setProg(b.dataset.n, ST[prog[b.dataset.n] ?? ''].next));
});
if ($('.st')) progHooks.push(() => $$('.st').forEach(b => {
  const st = prog[b.dataset.n] ?? '';
  if (b.dataset.st === st) return;
  b.dataset.st = st;
  b.firstChild.innerHTML = ST[st].svg;
  b.title = `${ST[st].name}（${ST[st].tip}）`;
  b.setAttribute('aria-label', `${b.dataset.n}：${ST[st].name}，${ST[st].tip}`);
}));
// 題目頁的兩個按鈕：再點一次就取消
$$('[data-prog]').forEach(b => b.addEventListener('click', () => setProg(b.dataset.prog, prog[b.dataset.prog] === b.dataset.set ? '' : b.dataset.set)));
if ($('[data-prog]')) progHooks.push(() => $$('[data-prog]').forEach(b => b.setAttribute('aria-pressed', String(prog[b.dataset.prog] === b.dataset.set))));
// 首頁卡片：這一集的題目都做完了，或有題目要複習，就加一個小標
if ($('.post[data-ns]')) progHooks.push(() => $$('.post[data-ns]').forEach(p => {
  const ns = p.dataset.ns.split(','), done = ns.filter(n => prog[n] === 'done').length, rev = ns.some(n => prog[n] === 'review');
  p.querySelector('.p-st')?.remove();
  const txt = rev ? '要複習' : done === ns.length ? '已完成' : done ? `完成 ${done}/${ns.length}` : '';
  if (txt) $('.post-meta', p).insertAdjacentHTML('afterbegin', `<span class="p-st ${rev ? 'review' : 'done'}">${txt}</span>`);
}));
// 一組題目的進度條
const progBar = (done, review, total) => ({ pct: total ? done / total * 100 : 0, txt: `已完成 ${done} / ${total}${review ? `　要複習 ${review}` : ''}` });
const countProg = ns => [ns.filter(n => prog[n] === 'done').length, ns.filter(n => prog[n] === 'review').length];
const barHTML = (name, ns) => { const { pct, txt } = progBar(...countProg(ns), ns.length); return `<b>${name}</b><i><u style="width:${pct}%"></u></i><em>${txt}</em>`; };

// ---- 刷題路線：流程圖的方塊打開旁邊的面板；目前開哪一份以網址的 #list-xxx 為準（可以分享，也能按上一頁關掉） ----
const dlg = $('#rm-dlg');
if (dlg) {
  const only = $('#rm-only'), panels = $$('.rm', dlg), nsOf = r => $$('.st', r).map(b => b.dataset.n);
  const cur = () => panels.find(x => '#' + x.id === location.hash);
  let pushed = false;                                   // 是從這一頁點開的 → 關掉時退回上一筆紀錄
  const sync = () => {
    const el = cur();
    if (!el) { if (dlg.open) dlg.close(); return; }
    panels.forEach(x => { x.hidden = x !== el; });
    dlg.setAttribute('aria-label', $('h2', el).textContent);
    if (!dlg.open) dlg.showModal();
    dlg.scrollTop = 0;
  };
  document.addEventListener('click', e => {
    const a = e.target.closest('a[href^="#list-"]');
    if (!a || e.ctrlKey || e.metaKey || e.shiftKey) return;
    if (dlg.contains(a)) { e.preventDefault(); location.replace(a.getAttribute('href')); }   // 面板裡換題單：不留紀錄，上一頁才會直接回到流程圖
    else pushed = true;
  });
  dlg.addEventListener('close', () => {
    if (!cur()) return;
    if (pushed) history.back(); else history.replaceState(null, '', location.pathname + location.search);
    pushed = false;
  });
  dlg.addEventListener('click', e => { if (e.target === dlg) dlg.close(); });   // 點面板外面
  $('#rm-close').addEventListener('click', () => dlg.close());
  addEventListener('hashchange', sync);
  const filter = () => {
    const on = only.checked;
    $$('.rm-p', dlg).forEach(p => { p.hidden = on && !p.hasAttribute('data-v'); });
    $$('.rm-stage', dlg).forEach(d => { d.hidden = on && !$('.rm-p[data-v]', d); d.open = on && !d.hidden; });
    panels.forEach(x => { $('.rm-none', x).hidden = !on || !!$('.rm-p[data-v]', x); });
  };
  only.checked = false;                                 // 重新整理時瀏覽器可能記住打勾，但畫面沒篩選
  only.addEventListener('change', filter);
  progHooks.push(() => {
    $('#rm-prog').innerHTML = barHTML('我的進度', nsOf(dlg));
    $('#fn-start').hidden = nsOf(dlg).some(n => prog[n]);
    panels.forEach(x => {
      const ns = nsOf(x), [done, rev] = countProg(ns), { pct, txt } = progBar(done, rev, ns.length), node = $(`.fn[href="#${x.id}"]`);
      $('.my-prog u', x).style.width = $('s', node).style.width = pct + '%';
      $('.my-prog em', x).textContent = txt;
      node.classList.toggle('done', done === ns.length);
      $$('.rm-stage', x).forEach(d => {
        const m = nsOf(d), [k] = countProg(m);
        $('em', d).textContent = k ? `${k} / ${m.length}` : `${m.length} 題`;
        d.classList.toggle('done', k === m.length);
      });
    });
  });
  sync();
}

// ---- 全部題目：排序與篩選（難度、標籤、進度可以一起用，條件會寫進網址） ----
const prList = $('#pr-list');
if (prList) {
  const sel = { lv: $('#f-lv'), tag: $('#f-tag'), st: $('#f-st') };
  const total = $$('li', prList).length;
  const qs = new URLSearchParams(location.search);
  for (const k in sel) { const v = qs.get(k); sel[k].value = [...sel[k].options].some(o => o.value === v) ? v : ''; }
  const stOf = li => prog[li.dataset.n] ?? 'none';
  const render = () => {
    const lv = sel.lv.value, tag = sel.tag.value, st = sel.st.value, on = !!(lv || tag || st);
    let n = 0;
    $$('li', prList).forEach(li => {
      li.hidden = !((!lv || li.dataset.lv === lv) && (!tag || li.dataset.tags.split('|').includes(tag)) && (!st || stOf(li) === st));
      if (!li.hidden) li.classList.toggle('alt', n++ % 2 === 0);   // 隔行底色只算看得到的
    });
    $$('.lv-box').forEach(b => b.setAttribute('aria-pressed', String(b.dataset.filter === lv)));
    const f = $('#pr-filter');
    f.textContent = on ? `符合 ${n} 題` : `共 ${total} 題`;
    if (on) { f.insertAdjacentHTML('beforeend', '<button type="button" id="pr-clear">清除條件</button>'); $('#pr-clear').addEventListener('click', () => { for (const k in sel) sel[k].value = ''; changed(); }); }
    $('#pr-empty').hidden = n > 0;
  };
  const changed = () => {
    const u = new URL(location.href);
    for (const k in sel) if (sel[k].value) u.searchParams.set(k, sel[k].value); else u.searchParams.delete(k);
    history.replaceState(null, '', u);
    render();
  };
  for (const k in sel) sel[k].addEventListener('change', changed);
  $$('.lv-box').forEach(b => b.addEventListener('click', () => { sel.lv.value = sel.lv.value === b.dataset.filter ? '' : b.dataset.filter; changed(); }));
  progHooks.push(() => {
    $('#my-prog').innerHTML = barHTML('我的進度', $$('li', prList).map(li => li.dataset.n));
    if (!sel.st.value) render();                        // 正在看「還沒做／要複習」時先不把剛點的那一題藏起來
  });
  // 排序：點別的按鈕換排序方式，再點同一個按鈕就反過來（箭頭顯示目前方向）
  const LV = { Easy: 0, Medium: 1, Hard: 2 };
  const by = {
    num: (x, y) => x.dataset.n - y.dataset.n,                                                      // 題號小 → 大
    level: (x, y) => (LV[x.dataset.lv] ?? 9) - (LV[y.dataset.lv] ?? 9) || x.dataset.n - y.dataset.n, // 簡單 → 困難
    date: (x, y) => y.dataset.date.localeCompare(x.dataset.date) || y.dataset.n - x.dataset.n,     // 新 → 舊
  };
  const ARROW = '<svg class="sort-dir" viewBox="0 0 24 24" width="16" height="16" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 4v16M2.5 16.5 6 20l3.5-3.5"/><path d="M13 6h9M13 12h6M13 18h3"/></svg>';
  const tabs = $$('.pr-tabs [data-sort]');
  let sortKey = 'date', desc = false;
  const sortList = () => {
    tabs.forEach(x => {
      const on = x.dataset.sort === sortKey;
      x.setAttribute('aria-selected', String(on));
      const old = x.querySelector('.sort-dir');
      if (old) old.outerHTML = '';
      if (on) { x.insertAdjacentHTML('beforeend', ARROW); x.classList.toggle('desc', desc); x.title = '再點一次反向排序'; }
      else { x.classList.toggle('desc', false); x.removeAttribute('title'); }
    });
    const cmp = by[sortKey] || by.date, items = $$('li', prList);
    items.sort(desc ? (x, y) => cmp(y, x) : cmp);
    items.forEach(li => prList.appendChild(li));
    render();
  };
  tabs.forEach(b => b.addEventListener('click', () => {
    if (b.dataset.sort === sortKey) desc = !desc; else { sortKey = b.dataset.sort; desc = false; }
    sortList();
  }));
  sortList();
}
showProg();

// ---- 站內搜尋（Ctrl+K 或 / 開啟） ----
const ALIAS = { 動態規劃: 'dp dynamic programming', 優先佇列: 'heap 堆積 priority_queue pq', 雙指針: 'two pointers 雙指標', 單調棧: 'monotonic stack 單調堆疊 stack', 有序集合: 'set ordered set', 模擬: 'simulation 博弈 game', 記憶化: 'memo memoization', 計數: 'count', 矩陣: 'matrix grid', 前綴最大值: 'prefix max 前綴', 數學: 'math gcd lcm 最大公因數 最小公倍數 互質 質數', 貪心: 'greedy 貪婪', 陣列: 'array', 一次掃描: 'one pass 線性掃描 linear scan', 滑動視窗: 'sliding window 雙指針', 單調佇列: 'monotonic deque queue 雙端佇列 單調隊列', 枚舉: 'enumeration brute force 暴力', 前綴和: 'prefix sum 前綴 奇偶 parity 前綴乘積 prefix product', 字串: 'string 回文 palindrome', 因數: 'divisor factor 約數 數論', 排序: 'sort sorting 計數排序 counting sort', 雜湊表: 'hash map unordered_map 哈希', 樹: 'tree 子樹 subtree', 深度優先搜尋: 'dfs depth first search 遞迴', 設計: 'design class 資料結構設計', 二分搜尋: 'binary search 二分 lower_bound', 滾動雜湊: 'rolling hash 字串雜湊 前綴雜湊 rabin karp', 背包: 'knapsack 0/1 背包 01背包', 並查集: 'union find disjoint set dsu', 圖: 'graph 連通塊', 排容原理: 'inclusion exclusion 容斥', 拓撲排序: 'topological sort topo kahn bfs 入度', 堆疊: 'stack 棧', 歐拉路徑: 'euler path eulerian hierholzer 一筆畫', 廣度優先搜尋: 'bfs breadth first search queue 佇列', 位元運算: 'bit manipulation bitmask xor 位運算 位元遮罩 二進位', 差分陣列: 'difference array diff 差分 區間加值' };
const ROOT = document.body.dataset.root || '';
const IDX = (window.SEARCH_INDEX || []).map(it => ({ ...it,
  hay: [it.title, it.zh, it.series, it.level, it.desc, ...it.tags, ...it.tags.map(t => ALIAS[t] || ''), ...it.nums.map(String)].join(' ').toLowerCase() }));
const sEl = $('#search'), sIn = $('#search-input'), sRes = $('#search-results');
let sSel = 0;
const escH = s => s.replace(/[&<>"]/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' })[c]);
// 標出符合的字：所有關鍵字合成一個規則，對原本的文字切一次，每段再各自轉成 HTML（分開做會切到前一次加上的標籤）
function mark(text, toks) {
  if (!toks.length) return escH(text);
  const any = [...toks].sort((a, b) => b.length - a.length).map(t => t.replace(/[.*+?^${}()|[\]\\]/g, '\\$&')).join('|');
  return text.split(new RegExp(`(${any})`, 'gi')).map((x, i) => i % 2 ? `<mark>${escH(x)}</mark>` : escH(x)).join('');
}
function runSearch() {
  const toks = sIn.value.trim().toLowerCase().split(/\s+/).filter(Boolean);
  const hits = IDX.map(it => {
    if (!toks.every(t => it.hay.includes(t))) return null;
    let score = 0;
    for (const t of toks) { if (it.nums.some(n => String(n) === t)) score += 10; if (it.title.toLowerCase().includes(t) || it.zh.toLowerCase().includes(t)) score += 5; if (it.tags.some(g => g.toLowerCase().includes(t))) score += 3; }
    return { it, score };
  }).filter(Boolean).sort((a, b) => b.score - a.score);
  sSel = 0;
  sRes.innerHTML = hits.length ? hits.map(({ it }, i) => `<li><a href="${ROOT}${it.url}" class="${i === 0 ? 'on' : ''}">
    <img src="${ROOT}${it.cover}" alt="" loading="lazy"><span class="r-main"><span class="r-title">${mark(it.title, toks)}</span>
    <span class="r-sub">${mark(it.zh, toks)} · ${escH(it.series)} · ${it.level}</span><span class="r-sub">${it.tags.map(t => mark(t, toks)).join('、')}</span></span></a></li>`).join('')
    : `<li class="search-empty">找不到「${escH(sIn.value)}」相關的題目</li>`;
}
function openSearch() { $('#rm-dlg')?.close(); sEl.hidden = false; sIn.value = ''; runSearch(); setTimeout(() => sIn.focus(), 0); document.body.style.overflow = 'hidden'; }
function closeSearch() { sEl.hidden = true; document.body.style.overflow = ''; }
if (sEl) {
  $('#search-btn').addEventListener('click', openSearch);
  $('#search-close').addEventListener('click', closeSearch);
  sEl.addEventListener('click', e => { if (e.target === sEl) closeSearch(); });
  sIn.addEventListener('input', runSearch);
  sIn.addEventListener('keydown', e => {
    const as = $$('a', sRes);
    if (e.key === 'ArrowDown' || e.key === 'ArrowUp') {
      e.preventDefault(); if (!as.length) return;
      sSel = (sSel + (e.key === 'ArrowDown' ? 1 : -1) + as.length) % as.length;
      as.forEach((a, i) => a.classList.toggle('on', i === sSel)); as[sSel].scrollIntoView({ block: 'nearest' });
    } else if (e.key === 'Enter' && as[sSel]) { location.href = as[sSel].href; }
  });
  addEventListener('keydown', e => {
    if (e.key === 'Escape' && !sEl.hidden) closeSearch();
    else if ((e.key === 'k' && (e.ctrlKey || e.metaKey)) || (e.key === '/' && !/INPUT|TEXTAREA/.test(document.activeElement.tagName))) { e.preventDefault(); openSearch(); }
  });
}

// C++ 語法上色（highlight.js，載入失敗也不影響閱讀）
if ($('pre code')) {
  const s = document.createElement('script');
  s.src = 'https://cdnjs.cloudflare.com/ajax/libs/highlight.js/11.9.0/highlight.min.js';
  s.onload = () => $$('pre code').forEach(el => window.hljs.highlightElement(el));
  document.head.appendChild(s);
}
