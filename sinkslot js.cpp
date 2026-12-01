// ==========================================
// 1. DOM Helpers & Formatting Utilities
// ==========================================
const $ = s => document.querySelector(s);

const esc = s => String(s).replace(/[&<>"]/g, c => ({
  '&': '&amp;',
  '<': '&lt;',
  '>': '&gt;',
  '"': '&quot;'
}[c]));

const H = [8, 9, 10, 12, 14, 16, 17, 18, 19, 20];
const ST = ['Order placed', 'Packed', 'Shipped', 'Out for delivery', 'Delivered'];

const f = h => `${h \% 12 \vert{}\vert{} 12}${h < 12 ? 'AM' : 'PM'}`;
const lab = h => `${f(h)}–${f(h + 1)}`;
const D = n => new Date(2026, 11, n);
const mon = n => n > 0 ? `December ${n}` : `November ${31 + n}`;

// ==========================================
// 2. Application State & Demo Data
// ==========================================
const S = {
  role: 'c', // 'c' = Customer, 'a' = Delivery Agent
  page: 'home',
  away: false,
  backup: '',
  notes: [],
  bk: {},
  hist: { 19: 4, 20: 2, 18: 1 },
  prefs: { wk: [19, 21], sat: [10, 17], sun: [8, 21] },
  once: null,
  sel: { o: [], day: 3, h: null },
  done: null,
  avoided: 6,
  orders: [
    { id: 'SS-1042', item: 'Wireless Earbuds', src: 'Demo Store', p: 'Ravi K. · QuickShip (demo)', loc: 'Block A, Demo Residency', day: 3, h: null, stage: 2 },
    { id: 'SS-1047', item: 'Running Shoes', src: 'Demo Fashion', p: 'Anita S. · SwiftCourier (demo)', loc: 'Block A, Demo Residency', day: 4, h: null, stage: 2 },
    { id: 'SS-1038', item: 'Desk Lamp', src: 'Demo Home', p: 'Ravi K. · QuickShip (demo)', loc: 'Block A, Demo Residency', day: 1, h: 18, stage: 3 },
    { id: 'SS-1021', item: 'Notebook Set', src: 'Demo Books', p: 'Anita S. · SwiftCourier (demo)', loc: 'Block A, Demo Residency', day: -3, h: 19, stage: 4 },
    { id: 'SS-1015', item: 'Phone Case', src: 'Demo Store', p: 'Ravi K. · QuickShip (demo)', loc: 'Block A, Demo Residency', day: -6, h: 11, stage: 4, missed: true }
  ]
};

const O = id => S.orders.find(o => o.id === id);

// ==========================================
// 3. Notifications (In-App, SMS & Email)
// ==========================================
function add(t, x) {
  S.notes.unshift({ t, x, time: 'Just now' });
  $('#nc').textContent = S.notes.length;
  drawer();
}

function drawer() {
  const n = S.notes[0];
  $('#dr').innerHTML = `
    <b>Notification centre</b>
    <div class="n mut">\${S.notes.length ? '' : 'Nothing yet. Schedule a delivery or simulate an update.'}</div>
    \${S.notes.slice(0, 8).map(item => `
      <div class="n">
        <b>${item.t}</b><br>${item.x}<br>
        <span class="mut">${item.time} · In-app ? SMS ? Email ?</span>
      </div>
    `).join('')}
    \${n ? `
      <div class="k" style="margin-top:10px">Simulated SMS</div>
      <div class="slot" style="text-align:left;margin:6px 0">SlotSync: ${n.x}</div>
      <div class="k">Simulated email</div>
      <div class="slot" style="text-align:left;font-weight:400;margin-top:6px">
        <b>Subject: ${n.t}</b><br>Hi, ${n.x} Manage it anytime in SlotSync.
      </div>
    ` : ''}
  `;
}

// ==========================================
// 4. Slot Capacity & Availability Engine
// ==========================================
function st(id, day, h) {
  const k = day + '|' + h;
  if (day < 2 && day != 1) return { s: 'unavail' };
  if (day == 1 && h <= 15) return { s: 'unavail' };
  const sd = day === 3 && h === 19 ? 4 : (day * 7 + h * 3) % 10;
  if (sd < 2) return { s: 'unavail' };
  const u = (sd % 4) + (S.bk[k] || 0);
  return u >= 3 ? { s: 'booked' } : { s: 'open', left: 3 - u };
}

function fits(day, h) {
  if (S.away) return false;
  if (S.once && S.once.day == day) return h >= S.once.a && h + 1 <= S.once.b;
  const w = D(day).getDay();
  const p = w == 0 ? S.prefs.sun : w == 6 ? S.prefs.sat : S.prefs.wk;
  return h >= p[0] && h + 1 <= p[1];
}

// ==========================================
// 5. Navigation & View Controller
// ==========================================
const NAV = [
  ['home', 'Home'],
  ['orders', 'My Orders'],
  ['schedule', 'Schedule Delivery'],
  ['track', 'Track Order'],
  ['how', 'How It Works'],
  ['support', 'Support']
];

function go(p, id) {
  S.page = p;
  if (id) {
    S.sel.o = [id];
    const o = O(id);
    S.sel.day = o.day > 1 ? o.day : 3;
    S.sel.h = null;
    S.done = null;
  }
  scrollTo(0, 0);
  render();
}

function swap() {
  S.role = S.role == 'c' ? 'a' : 'c';
  go(S.role == 'c' ? 'orders' : 'agent');
}

const pill = o => o.missed
  ? `<span class="st bad">Missed</span>`
  : o.stage == 4
    ? `<span class="st ok">Delivered</span>`
    : o.delay
      ? `<span class="st w">Delayed</span>`
      : `<span class="st ${o.stage == 3 ? 'w' : ''}">${ST[o.stage]}</span>`;

const when = o => o.h == null ? 'No slot chosen yet' : `${mon(o.day)},${lab(o.h)}`;

function render() {
  const c = S.role == 'c';
  $('#nav').innerHTML = (c ? NAV : [['agent', 'Agent Dashboard'], ['route', 'Route Plan']])
    .map(([k, v]) => `<button class="\${S.page == k ? 'on' : ''}" onclick="go('${k}')">${v}</button>`)
    .join('');

  $('#role').textContent = c ? '?? Customer · switch to agent' : '?? Agent · switch to customer';
  $('#nc').textContent = S.notes.length;

  const views = { home, orders, schedule, track, how, support, agent, route };
  $('#app').innerHTML = `<div class="fade">\${views[S.page]()}</div>`;

  // Trigger scroll-reveal animations on the home page
  if (S.page == 'home') {
    const io = new IntersectionObserver(es => es.forEach(e => {
      if (e.isIntersecting) {
        e.target.classList.add('visible');
        io.unobserve(e.target);
      }
    }));
    document.querySelectorAll('.reveal').forEach(e => io.observe(e));
  }
}

// ==========================================
// 6. Page Views (Customer)
// ==========================================
function home() {
  const archSvg = `<svg viewBox="0 0 160 170" aria-hidden="true"><path d="M15 140H145" stroke="#75836b" stroke-width="2"/><rect x="38" y="25" width="84" height="115" rx="42" fill="#f5f0df"/><rect x="60" y="60" width="40" height="80" rx="3" fill="#829a87"/><circle cx="91" cy="101" r="3" fill="#f5f0df"/><path d="M25 112l28-12 28 12v32H25z" fill="#b98d58"/><path d="M25 112h56M53 101v20" stroke="#f5e1bf" stroke-width="3"/></svg>`;
  return `
    <section class="hero">
      <div>
        <span class="k">Smart delivery scheduling</span>
        <h1>Your package.<br>Your time.</h1>
        <p class="mut" style="font-size:17px">E-commerce gives you a date, never a time. SlotSync lets you pick a delivery window that matches your day, then tells the delivery agent. No more missed deliveries or repeated calls.</p>
        <div class="row">
          <button class="btn" onclick="go('schedule','SS-1042')">Schedule My Delivery</button>
          <button class="btn s" onclick="go('track')">Track My Order</button>
        </div>
        <p class="k" style="margin-top:22px">Don’t plan your day around your delivery. Plan your delivery around your day.</p>
      </div>
      <div class="phone">
        <div class="k">Parcel waiting</div>
        <h3 style="margin:6px 0 14px">?? Your parcel is here</h3>
        <div class="k" style="margin-bottom:8px">Choose delivery time · Dec 3</div>
        <div class="sl" style="grid-template-columns:1fr 1fr">
          <div class="slot">6–7 PM</div>
          <div class="slot sel">7–8 PM</div>
          <div class="slot">8–9 PM</div>
          <div class="slot booked">Full</div>
        </div>
        <button class="btn" style="width:100%;margin-top:12px" onclick="go('schedule','SS-1042')">DELIVER AT 7 PM</button>
        <svg viewBox="0 0 280 70" width="100%" style="margin-top:14px">
          <rect x="8" y="18" width="46" height="40" rx="6" fill="#c4b5fd"/>
          <path d="M8 30h46M31 18v12" stroke="#0a0f24" stroke-width="3"/>
          <circle cx="130" cy="38" r="24" fill="none" stroke="#2dd4bf" stroke-width="3"/>
          <path d="M130 24v14l9 6" stroke="#fbbf24" stroke-width="3" fill="none"/>
          <rect x="200" y="14" width="64" height="48" rx="8" fill="none" stroke="#c4b5fd" stroke-width="3"/>
          <path d="M200 28h64" stroke="#c4b5fd" stroke-width="3"/>
          <circle cx="232" cy="46" r="6" fill="#fbbf24"/>
        </svg>
      </div>
    </section>

    <section class="sec reveal" style="text-align:center">
      <span class="k">Made for everyday life</span>
      <h2>Every package. One perfect time.</h2>
      <div class="fan">
        <article tabindex="0" style="--c:#e5d2b6;--r:-16deg;--y:32px">\${archSvg}<small>Order</small></article>
        <article tabindex="0" style="--c:#c6d3c4;--r:-8deg;--y:16px">\${archSvg}<small>Notify</small></article>
        <article tabindex="0" style="--c:#e8dfca;--r:0deg;--y:0px">\${archSvg}<small>Schedule</small></article>
        <article tabindex="0" style="--c:#b9cbbd;--r:8deg;--y:16px">\${archSvg}<small>Dispatch</small></article>
        <article tabindex="0" style="--c:#d9c4a6;--r:16deg;--y:32px">\${archSvg}<small>Arrive</small></article>
      </div>
      <button class="btn" onclick="go('schedule','SS-1042')">Find my delivery time</button>
    </section>

    <section class="darkband reveal">
      <span class="k" style="color:#c6d3c4">The everyday problem</span>
      <h2>Life doesn't wait.<br>Neither should your deliveries.</h2>
      <details><summary>Missed deliveries</summary><p>Choose a time when you can actually receive your parcel.</p></details>
      <details><summary>Repeated phone calls</summary><p>Share a confirmed delivery window with the agent.</p></details>
      <details><summary>Uncertain arrival times</summary><p>See available windows and get updates if plans change.</p></details>
    </section>

    <section class="sec editorial reveal">
      <div>
        <span class="k">A proposed local hub</span>
        <h2>From the hub to your doorstep.</h2>
        <p class="mut">A secure collection point could hold eligible parcels until your chosen delivery window. Pick 7–8 PM after work and receive your package at home.</p>
        <button class="btn" onclick="go('schedule','SS-1042')">Try scheduling</button>
      </div>
      <div class="arch">\${archSvg}</div>
    </section>

    <section class="sec">
      <span class="k">Features</span>
      <h2>Built around real life</h2>
      <div class="g g4" style="margin-top:14px">
        \${[
          ['???', 'Smart availability', 'Set weekly hours; we recommend matching slots.'],
          ['??', 'Parcel grouping', 'Combine orders into one window.'],
          ['??', 'Delay assistant', 'Get alternative slots if a delivery runs late.'],
          ['????????', 'Backup receiver', 'Nominate someone you trust.'],
          ['??', 'Preference memory', 'We remember your favourite times.'],
          ['?', 'Quick availability', 'One tap: home or away.'],
          ['???', 'Multi-platform ready', 'Amazon, Flipkart, Myntra, Meesho, couriers: future integrations (not connected).'],
          ['??', 'Delivery analytics', 'Missed deliveries avoided, time saved.']
        ].map(a => `<div class="card"><div style="font-size:24px">${a[0]}</div><h3>${a[1]}</h3><span class="mut">${a[2]}</span></div>`).join('')}
      </div>
    </section>

    \${how()}

    <section class="sec">
      <span class="k">Who pays? · Illustrative business model</span>
      <h2>Societies and property managers fund it. Residents get control.</h2>
      <div class="g g2" style="margin-top:12px">
        <div class="card">?? Societies and ????? property managers pay the platform for secure parcel handling and scheduled drop-offs.</div>
        <div class="card">?? Residents finally get control over when parcels arrive. Concept only, not a live pricing plan.</div>
      </div>
    </section>

    <section class="sec">
      <h2>FAQ</h2>
      \${[
        ['Is this connected to real couriers?', 'No. This prototype uses demo orders and simulated updates. Real integrations are planned.'],
        ['What if my plans change?', 'Reschedule from My Orders until the parcel is out for delivery.'],
        ['Can someone else receive it?', 'Yes. Add a backup receiver when you confirm a slot.'],
        ['How is my data protected?', 'In production: Supabase auth, row-level security and encrypted storage. Here, nothing leaves your browser.']
      ].map(a => `<details><summary>${a[0]}</summary><p class="mut">${a[1]}</p></details>`).join('')}
    </section>
  `;
}

function how() {
  return `
    <section class="sec" id="how">
      <span class="k">How it works</span>
      <h2>Parcel arrives. You get notified. You pick the time.</h2>
      <div class="g g4" style="margin-top:14px">
        \${[
          ['??', 'Order is shipped', 'Your platform shares the expected delivery date.'],
          ['??', 'You are notified', 'SlotSync alerts you to choose a window.'],
          ['??', 'You pick a slot', 'We check capacity and your availability.'],
          ['??', 'Agent is synced', 'The agent’s route updates to your window.']
        ].map((a, i) => `
          <div class="card">
            <span class="k">Step ${i + 1}</span>
            <div style="font-size:26px">${a[0]}</div>
            <h3>${a[1]}</h3>
            <span class="mut">${a[2]}</span>
          </div>
        `).join('')}
      </div>
    </section>
  `;
}

function card(o) {
  const lock = o.stage >= 3;
  const up = o.stage < 4 && !o.missed;
  return `
    <div class="card">
      <div class="row" style="justify-content:space-between">
        <div><b>\${o.item}</b> <span class="mut">· \${o.id} · ${o.src}</span></div>${pill(o)}
      </div>
      <p class="mut" style="margin:8px 0">
        Expected: ${o.day > 0 ? mon(o.day) : 'delivered'} · Partner: ${o.p}<br>
        Slot: <b style="color:var(--tx)">\${o.h == null ? 'Not scheduled' : when(o)}</b>
      </p>
      \${o.delay ? `<div class="warn">?? Delay assistant: your agent reported a delay. Try <b>${[19, 20].map(lab).join(' or ')}</b> tomorrow.</div>` : ''}
      <div class="row">
        \${up ? `
          <button class="btn sm" ${lock ? 'disabled title="Locked: delivery in progress"' : ''} onclick="go('schedule','${o.id}')">
            ${o.h == null ? 'Schedule' : 'Reschedule delivery'}
          </button>
          <button class="btn s sm" onclick="S.sel.o=['${o.id}'];go('track')">Track</button>
        ` : ''}
        \${lock && up ? '<span class="mut" style="font-size:12px">Changes locked while out for delivery</span>' : ''}
      </div>
    </div>
  `;
}

function orders() {
  const a = S.orders.filter(o => o.stage < 4);
  const done = S.orders.filter(o => o.stage == 4 && !o.missed);
  const m = S.orders.filter(o => o.missed);
  const p = S.prefs;
  const R = [7, 8, 9, 10, 17, 18, 19, 20, 21];
  const sel = (k, i, v, r) => `<select onchange="S.prefs.\${k}[${i}]=+this.value">${r.map(x => `<option value="${x}" ${x == v ? 'selected' : ''}>${f(x)}</option>`).join('')}</select>`;
  const top = Object.entries(S.hist).sort((a, b) => b[1] - a[1])[0];

  return `
    <section class="sec">
      <span class="k">Customer dashboard</span>
      <h2>Hello, Demo Customer</h2>
      <div class="g g4" style="margin:14px 0">
        <div class="card"><div class="k">Delivered on time</div><h2>\${done.length + S.avoided}</h2></div>
        <div class="card"><div class="k">Missed avoided</div><h2>\${S.avoided}</h2></div>
        <div class="card"><div class="k">Time saved (est.)</div><h2>\${S.avoided * 45 + done.length * 20} min</h2></div>
        <div class="card"><div class="k">Usual time</div><h2>\${top ? lab(+top[0]) : '-'}</h2><span class="mut">Preference memory</span></div>
      </div>
      <div class="g" style="grid-template-columns:2fr 1fr;align-items:start">
        <div class="g">
          <h3>Upcoming (${a.length})</h3>${a.map(card).join('')}
          <h3>Completed</h3>
          \${done.map(card).join('')}
          <h3>Missed</h3>
          \${m.map(card).join('')}
        </div>
        <div class="g">
          <div class="card">
            <h3>Quick availability</h3>
            <button class="btn \${S.away ? 's' : 't'}" onclick="S.away=!S.away;add('Availability updated',S.away?'You are marked unavailable. Recommendations paused.':'You are marked available.');render()">
              \${S.away ? '?? Unavailable. Tap to be available' : '?? Available'}
            </button>
          </div>
          <div class="card">
            <h3>Weekly availability</h3>
            <p class="mut">
              Mon–Fri ${sel('wk', 0, p.wk[0], R)} to${sel('wk', 1, p.wk[1], R)}<br>
              Sat ${sel('sat', 0, p.sat[0], R)} to${sel('sat', 1, p.sat[1], R)}<br>
              Sun ${sel('sun', 0, p.sun[0], R)} to${sel('sun', 1, p.sun[1], R)}
            </p>
          </div>
          <div class="card">
            <h3>One-time availability</h3>
            <p class="mut">
              Home on <select id="od">\${[2, 3, 4, 5, 6].map(d => `<option value="${d}">${mon(d)}</option>`)}</select>
              <select id="oa">\${[8, 10, 12, 17, 19].map(x => `<option value="${x}">${f(x)}</option>`)}</select> to
              <select id="ob">\${[12, 17, 19, 21].map(x => `<option value="${x}" ${x == 21 ? 'selected' : ''}>${f(x)}</option>`)}</select>
            </p>
            <button class="btn sm" onclick="S.once={day:+\$('#od').value,a:+$('#oa').value,b:+$('#ob').value};add('One-time availability set','You will be home on '+mon(S.once.day)+', '+f(S.once.a)+' to '+f(S.once.b)+'.');render()">Save</button>
            \${S.once ? `<p class="demo" style="display:inline-block">Set: ${mon(S.once.day)}</p>` : ''}
          </div>
        </div>
      </div>
    </section>
  `;
}

function schedule() {
  const s = S.sel;
  const all = S.orders.filter(o => o.stage < 3 && !o.missed);
  if (!s.o.length && all.length) s.o = [all[0].id];

  const sl = H.map(h => ({ h, ...st(0, s.day, h) })).map(x => ({ ...x, fit: x.s == 'open' && fits(s.day, x.h) }));
  const recs = [];
  for (let d = 2; d <= 8 && recs.length < 3; d++) {
    H.forEach(h => {
      if (recs.length < 3 && st(0, d, h).s == 'open' && fits(d, h)) recs.push([d, h]);
    });
  }
  recs.sort((a, b) => (S.hist[b[1]] || 0) - (S.hist[a[1]] || 0));

  const cal = Array(2).fill('<span></span>').join('') +
    Array.from({ length: 31 }, (_, i) => i + 1)
      .map(d => `<button class="\${s.day == d ? 'sel' : ''} ${d == 1 ? 'td' : ''}" ${d < 1 || d > 14 ? 'disabled' : ''} onclick="S.sel.day=${d};S.sel.h=null;render()">${d}</button>`)
      .join('');

  if (S.done) {
    return `
      <section class="sec">
        <div class="msg fade"><h3>? Confirmed</h3>\${S.done}</div>
        <p class="mut">Simulated notification sent to the agent and to you by SMS and email.</p>
        <div class="row">
          <button class="btn" onclick="S.done=null;go('orders')">Back to dashboard</button>
          <button class="btn s" onclick="S.done=null;go('track')">Track order</button>
        </div>
      </section>
    `;
  }

  return `
    <section class="sec">
      <span class="k">Schedule or reschedule</span>
      <h2>Pick a date and time</h2>
      <div class="card" style="margin:12px 0">
        <b>Orders</b> <span class="mut">(select several to group them in one window)</span>
        <div class="row" style="margin-top:8px">
          \${all.map(o => `<label class="pill"><input type="checkbox" ${s.o.includes(o.id) ? 'checked' : ''} onchange="this.checked?S.sel.o.push('${o.id}'):S.sel.o=S.sel.o.filter(x=>x!='${o.id}');render()"> ${o.item} · ${o.id}</label>`).join('')}
        </div>
      </div>
      <div class="g g2" style="align-items:start">
        <div class="card">
          <b>December 2026</b>
          <div class="cal" style="margin-top:10px">
            \${['S', 'M', 'T', 'W', 'T', 'F', 'S'].map(d => `<b>${d}</b>`).join('')}
            \${cal}
          </div>
          <p class="mut" style="font-size:12px">Bookable: next 14 days. Outlined = today.</p>
        </div>
        <div class="card">
          <b>\${mon(s.day)}</b> <span class="mut">· 3 deliveries per slot</span>
          <div class="
