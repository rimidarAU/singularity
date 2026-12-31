(function () {
  var root = document.documentElement;
  var N = 7;
  var seen = 0; /* ratchet: what has been seen cannot be unseen */

  /* ---- per-visit seed: no two readers get the same page ---- */
  var seed = (Date.now() ^ (Math.random() * 0xffffffff)) >>> 0;
  function rng(s) { return function () { s |= 0; s = s + 0x6D2B79F5 | 0; var t = Math.imul(s ^ s >>> 15, 1 | s); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296; }; }

  /* ---- text corruption ---- */
  var GLYPH = { o:'ꙮ', O:'Ꙩ', a:'α', e:'ε', i:'ι', t:'†', s:'ſ', n:'и', h:'ħ', y:'γ', u:'υ', r:'ɾ', l:'ł', d:'∂', c:'ͼ', k:'ϰ', m:'ɱ', g:'ƍ', w:'ω', p:'ρ', f:'ϝ', b:'ƅ', v:'ѵ' };
  var VOID = ['▯','▯','▯','⛧','∴','⊙','𓂀','ꙮ','𒉡','𝋠'];
  /* scripture and old words are left whole: Hebrew, Devanagari, Tibetan, cuneiform */
  var KEEP = /[\u0590-\u05FF\u0900-\u097F\u0F00-\u0FFF]|\uD808[\uDC00-\uDFFF]/;
  var nodes = [];
  function collect() {
    var sel = document.querySelectorAll('[data-corrupt]');
    for (var i = 0; i < sel.length; i++) {
      var depth = parseFloat(sel[i].getAttribute('data-corrupt')) || 1;
      var walker = document.createTreeWalker(sel[i], NodeFilter.SHOW_TEXT, null);
      var n;
      while ((n = walker.nextNode())) {
        if (!n.nodeValue.trim() || KEEP.test(n.nodeValue)) continue;
        var tag = n.parentNode.tagName;
        if (tag === 'SCRIPT' || tag === 'STYLE' || tag === 'SUB') continue;
        nodes.push({ n: n, src: n.nodeValue, depth: depth, salt: (seed + nodes.length * 7919) >>> 0 });
      }
    }
  }
  function corrupt(rec, p) {
    /* intensity rises with how far the reader has gone and how deep this text sits */
    var k = Math.max(0, p - 0.22) * rec.depth;
    if (k <= 0) { if (rec.n.nodeValue !== rec.src) rec.n.nodeValue = rec.src; return; }
    var r = rng(rec.salt), out = '', s = Array.from(rec.src), i, ch, x;
    var swap = Math.min(0.42, k * k * 0.9), voidp = Math.min(0.14, Math.max(0, k - 0.55) * 0.5), dup = Math.min(0.08, Math.max(0, k - 0.7) * 0.4);
    for (i = 0; i < s.length; i++) {
      ch = s[i]; x = r();
      if (/\s/.test(ch)) { out += ch; if (dup && r() < dup) out += (r() < .5 ? 'ꙮ ' : '⛧ '); continue; }
      if (x < voidp) out += VOID[(r() * VOID.length) | 0];
      else if (x < voidp + swap && GLYPH[ch]) out += GLYPH[ch];
      else if (x < voidp + swap + swap * 0.3 && GLYPH[ch.toLowerCase()]) out += GLYPH[ch.toLowerCase()].toUpperCase();
      else out += ch;
    }
    if (rec.n.nodeValue !== out) rec.n.nodeValue = out;
  }
  var pending = false;
  function recorrupt() {
    if (pending) return; pending = true;
    requestAnimationFrame(function () { pending = false; for (var i = 0; i < nodes.length; i++) corrupt(nodes[i], seen); });
  }

  /* ---- drone ---- */
  var audio = null;
  function buildAudio() {
    var AC = window.AudioContext || window.webkitAudioContext; if (!AC) return null;
    var ctx = new AC();
    var master = ctx.createGain(); master.gain.value = 0;
    var filt = ctx.createBiquadFilter(); filt.type = 'lowpass'; filt.frequency.value = 220; filt.Q.value = 2;
    var trem = ctx.createGain(); trem.gain.value = 1;
    var lfo = ctx.createOscillator(); lfo.type = 'sine'; lfo.frequency.value = 0.12;
    var lfoG = ctx.createGain(); lfoG.gain.value = 0.15;
    lfo.connect(lfoG); lfoG.connect(trem.gain);
    var oscs = [];
    function osc(type, f, g) { var o = ctx.createOscillator(); o.type = type; o.frequency.value = f; var gn = ctx.createGain(); gn.gain.value = g; o.connect(gn); gn.connect(filt); o.start(); oscs.push({ o: o, g: gn, f: f }); }
    osc('sine', 55, 0.6); osc('sawtooth', 55.4, 0.08); osc('sine', 82.4, 0.25); osc('triangle', 110.6, 0.0); osc('sawtooth', 164.8, 0.0);
    /* breath of noise */
    var buf = ctx.createBuffer(1, ctx.sampleRate * 2, ctx.sampleRate), d = buf.getChannelData(0), last = 0;
    for (var i = 0; i < d.length; i++) { var w = Math.random() * 2 - 1; last = (last + 0.02 * w) / 1.02; d[i] = last * 3.5; }
    var noise = ctx.createBufferSource(); noise.buffer = buf; noise.loop = true;
    var nG = ctx.createGain(); nG.gain.value = 0; noise.connect(nG); nG.connect(filt); noise.start();
    var duck = ctx.createGain(); filt.connect(trem); trem.connect(duck); duck.connect(master); master.connect(ctx.destination); lfo.start();
    return { ctx: ctx, master: master, duck: duck, filt: filt, lfo: lfo, lfoG: lfoG, oscs: oscs, nG: nG };
  }
  function tuneAudio(p) {
    if (!audio) return;
    var t = audio.ctx.currentTime, ramp = 0.6;
    var det = p * p * 900;                                /* cents of drift at the end */
    audio.oscs[1].o.detune.setTargetAtTime(det * 0.4, t, ramp);
    audio.oscs[2].o.detune.setTargetAtTime(-det * 0.25, t, ramp);
    audio.oscs[3].g.gain.setTargetAtTime(Math.max(0, p - 0.35) * 0.35, t, ramp);
    audio.oscs[3].o.detune.setTargetAtTime(det, t, ramp);
    audio.oscs[4].g.gain.setTargetAtTime(Math.max(0, p - 0.7) * 0.25, t, ramp);
    audio.oscs[4].o.detune.setTargetAtTime(-det * 1.3, t, ramp);
    audio.filt.frequency.setTargetAtTime(220 + p * p * 2600, t, ramp);
    audio.filt.Q.setTargetAtTime(2 + p * 10, t, ramp);
    audio.lfo.frequency.setTargetAtTime(0.12 + p * p * 7, t, ramp);
    audio.lfoG.gain.setTargetAtTime(0.15 + p * 0.6, t, ramp);
    audio.nG.gain.setTargetAtTime(Math.max(0, p - 0.5) * 0.5, t, ramp);
  }
  var btn = document.getElementById('snd');
  var on = false;
  function setLabel() { if (!btn) return; btn.textContent = on ? '☉ sound on' : '☉ sound'; btn.setAttribute('aria-pressed', on ? 'true' : 'false'); }
  if (btn) btn.addEventListener('click', function () {
    if (!audio) { audio = buildAudio(); if (!audio) { btn.textContent = 'no sound here'; return; } }
    if (audio.ctx.state === 'suspended') audio.ctx.resume();
    on = !on;
    audio.master.gain.setTargetAtTime(on ? 0.09 : 0, audio.ctx.currentTime, on ? 2.5 : 0.8);
    tuneAudio(seen); setLabel();
  });

  /* ---- memory: what you read is reworded once it is out of sight ---- */
  var MEMORY = {
    "In an ordinary collapse the horizon forms first. The singularity arrives afterwards, already wrapped, and no signal from it can reach anyone outside. Whatever the equations do at infinite density, the universe is spared the sight. Penrose named this hope": ["In an ordinary collapse the horizon forms first. This was not an ordinary collapse. It arrived wrapped, and it unwrapped itself slowly, so that we would understand it was a choice. We named our last hope"],
    ": every singularity comes dressed.": [": it had not heard of it."],
    "It is a conjecture, not a theorem. Nobody has proved that nature obeys it. Spin a black hole too fast, or load it with too much charge, and the formula for the horizon radius asks for the square root of a negative number. There is no horizon to form. The thing at the centre is simply": ["It was a conjecture. Then one of us looked, and would not stop describing it, and after that the rest of us did not need to look. We closed our eyes and it was still in front of us. The thing at the centre is simply"],
    ", in plain view, like an open wound in the sky.": [", on the inside of the lid."],
    "At a black hole you watch things slow, redden and freeze at the edge; the horizon hides the ending. Here there is no edge. Light leaves the centre and arrives. Objects falling in do not freeze; they reach the point of infinite curvature while you watch, and the light of that arrival comes back out to you. In some solutions it comes not redshifted to nothing but": ["You watched it slow, redden and freeze, and you thought the edge was hiding it. It was waiting at the edge. It has had a long time to learn what a face is. Now you are close enough, and the light coming off yours is"],
    ", piled up, every moment of the collapse delivered at once.": [", piled up, every moment of you delivered at once."],
    'Cosmic censorship': ['Cosmic confession'],
    'The decency hypothesis': ['The hunger hypothesis'],
    'Physics does not break at a naked singularity. Physics continues. That is the problem: it continues from a point where it cannot tell you what happens next.': ['Physics does not break at a naked singularity. Physics begs. That is the problem: it begs at a point that can hear it.'],
    'It has no edge.': ['You have no edge.'],
    'is a courtesy.': ['was a courtesy.', 'was never here.'],
    'Nothing stalls.': ['Something stalls.', 'You stalled.'],
    'stop': ['keep'],
    'answering.': ['answering.', 'asking.'],
    'There is no safe distance': ['There was a safe distance', 'You were the safe distance'],
    'Compactness: 100%': ['Compactness: 101%', 'Compactness: you'],
    'Nothing you see here is the hole. It is the light that nearly escaped.': ['Nothing you see here is the light. It is the hole that nearly escaped.', 'That was never a hole. It was closed.']
  };
  function remember() {
    if (!window.IntersectionObserver) return;
    var walker = document.createTreeWalker(document.querySelector('.shell'), NodeFilter.SHOW_TEXT, null), n, watched = [];
    while ((n = walker.nextNode())) {
      var key = n.nodeValue.trim();
      if (!Object.prototype.hasOwnProperty.call(MEMORY, key)) continue;
      var rec = null;
      for (var i = 0; i < nodes.length; i++) if (nodes[i].n === n) rec = nodes[i];
      watched.push({ n: n, rec: rec, el: n.parentNode, src: n.nodeValue, key: key, step: 0, met: false });
    }
    var io = new IntersectionObserver(function (entries) {
      entries.forEach(function (e) {
        watched.forEach(function (w) {
          if (w.el !== e.target) return;
          if (e.isIntersecting) { w.met = true; return; }
          if (!w.met || w.step >= MEMORY[w.key].length) return;
          w.met = false;
          var text = w.src.replace(w.key, MEMORY[w.key][w.step++]);
          if (w.rec) { w.rec.src = text; recorrupt(); } else w.n.nodeValue = text;
        });
      });
    });
    watched.forEach(function (w) { io.observe(w.el); });
  }

  /* ---- vertigo ---- */
  var rolls = [], again = null, gauge = null;
  function unsettle() {
    /* the opening again, upside down, after the end */
    var hero = document.querySelector('.hero');
    again = hero.cloneNode(true);
    again.classList.add('again');
    again.setAttribute('aria-hidden', 'true');
    document.querySelector('.shell').appendChild(again);
    /* a position marker that turns back */
    gauge = document.createElement('div');
    gauge.className = 'gauge';
    gauge.setAttribute('aria-hidden', 'true');
    document.body.appendChild(gauge);
    var els = document.querySelectorAll('.shell > section, .shell > .lection');
    for (var i = 0; i < els.length; i++) { els[i].classList.add('roll'); if (i % 2) els[i].classList.add('odd'); rolls.push(els[i]); }
  }
  function lean(p) {
    var vh = window.innerHeight, mid = window.scrollY + vh / 2;
    for (var i = 0; i < rolls.length; i++) {
      var el = rolls[i], top = el.offsetTop, h = el.offsetHeight;
      /* level while it crosses the middle of the screen, leaning everywhere else */
      var q = mid < top ? (top - mid) / vh : mid > top + h ? (top + h - mid) / vh : 0;
      var s = (top + h / 2 - mid) / ((h + vh) / 2);
      el.style.setProperty('--q', Math.max(-1, Math.min(1, q)).toFixed(4));
      el.style.setProperty('--s', Math.max(-1, Math.min(1, s)).toFixed(4));
    }
    var g = p < 0.4 ? p : 0.4 * (1 - (p - 0.4) / 0.6);
    gauge.style.transform = 'translateY(' + (g * 88 / 0.4).toFixed(2) + 'vh)';
  }
  document.addEventListener('visibilitychange', function () {
    document.title = document.hidden ? 'Where did you go?' : 'Naked Singularity';
  });

  /* ---- dread: everything here stays in the page; nothing is stored or sent ---- */
  var UNDER = ['it was not hidden from us.', 'we covered it', 'because it asked us', '', 'to stop', 'looking first.', 'nobody could.', 'it is patient', '', 'it has', 'learned the shape of', 'a person reading.', 'hold still.'];
  var WHISPERS = [
    ['nothing is wrong yet', 'you can keep reading'],
    ['it noticed when you stopped', 'something on this page is not text', 'that line was different before'],
    ['you are easier to find when you hold still', 'it is reading at the same speed as you', 'do not say the next line aloud'],
    ['it is using your eyes to see this room', 'do not check behind you', 'it was never further away than this']
  ];
  var gazes = [], whisper = null, tally = null, start = Date.now(), moved = Date.now(), left = 0, said = {}, stop = { s: 0, at: '' };
  function make(tag, cls, parent) { var e = document.createElement(tag); if (cls) e.className = cls; parent.appendChild(e); return e; }
  /* one eye on an n by n grid: a stepped lid, dithered corners, a ring and a pupil */
  var NS = 'http://www.w3.org/2000/svg';
  function cells(n, test) {
    var c = (n - 1) / 2, d = '', x, y, run;
    for (y = 0; y < n; y++) for (x = 0; x < n; x++) {
      if (!test(x - c, y - c)) continue;
      for (run = 1; x + run < n && test(x + run - c, y - c); run++);
      d += 'M' + x + ' ' + y + 'h' + run + 'v1h-' + run + 'z'; x += run;
    }
    return d;
  }
  function layer(cls, parent, n) {
    var s = document.createElementNS(NS, 'svg'); s.setAttribute('class', cls); s.setAttribute('viewBox', '0 0 ' + n + ' ' + n); parent.appendChild(s); return s;
  }
  function ink(svg, colour, d) { var e = document.createElementNS(NS, 'path'); e.setAttribute('fill', colour); e.setAttribute('d', d); svg.appendChild(e); return e; }
  function drawEye(parent, n, kind, rays) {
    var W = rays ? n * 0.42 : (n - 1) / 2, H = W * (kind === 2 ? 0.36 : 0.5), t = rays ? 2 : 1, R = Math.max(2, W * 0.36);
    function lid(x, y, inset) { var w = W - inset * 1.6, u = Math.abs(x) / w; return u <= 1 && Math.abs(y) <= (H - inset) * Math.cos(u * Math.PI / 2) + 0.25; }
    var back = layer('white', parent, n), ball = layer('ball', parent, n);
    if (rays) ink(back, '#000', cells(n, function (x, y) {
      var a = Math.atan2(y, x) * 180 / Math.PI, step = Math.round(a / 22.5) * 22.5, r = Math.sqrt(x * x + y * y), off = r * Math.abs(Math.sin((a - step) * Math.PI / 180));
      return Math.abs(Math.sin(step * Math.PI / 180)) > 0.3 && off < 1.1 && r > W * 0.8 && r < W * (step % 45 ? 0.94 : 1.12);
    }));
    ink(back, '#000', cells(n, function (x, y) { return lid(x, y, 0); }));
    ink(back, '#fff', cells(n, function (x, y) {
      if (!lid(x, y, 0)) return false;
      return !lid(x, y, t) || (Math.abs(x) > W * 0.56 && lid(x, y, t * 2) && (Math.round(x) + Math.round(y)) % 2 === 0);
    }));
    ink(ball, '#fff', cells(n, function (x, y) { var r = Math.sqrt(x * x + y * y); return r <= R && !(rays && r > R * 0.74 && r < R * 0.86); }));
    var pupil = ink(ball, '#000', '');
    var g = { ball: ball, unit: n, size: -1, dilate: function (k) {
      var r = Math.max(1, Math.round(R * (0.28 + 0.3 * k)));
      if (r === g.size) return; g.size = r;
      pupil.setAttribute('d', cells(n, function (x, y) {
        if (kind === 1) return Math.abs(x) / Math.max(0.6, r * 0.5) + Math.abs(y) / (R * 0.95) <= 1;
        return Math.abs(x) + Math.abs(y) <= r + 0.5;
      }));
    } };
    g.dilate(0);
    return g;
  }
  function awaken() {
    var bars = document.querySelectorAll('.wall i');
    for (var i = 0; i < bars.length; i++) bars[i].textContent = UNDER[i] || '';
    var holes = document.querySelectorAll('.hero .hole');
    for (i = 0; i < holes.length; i++) {
      var g = make('div', 'gaze', holes[i]);
      var eye = drawEye(g, 81, 0, true);
      eye.el = g; eye.hole = g; eye.turn = holes[i].parentNode === again ? -1 : 1;
      gazes.push(eye);
    }
    whisper = make('div', 'whisper', document.body);
    whisper.setAttribute('aria-hidden', 'true');
    make('span', '', whisper);
    tally = document.createElement('div');
    tally.className = 'tally';
    for (i = 0; i < 4; i++) make('p', '', tally);
    again.parentNode.insertBefore(tally, again);
    window.addEventListener('pointermove', watch, { passive: true });
    window.addEventListener('pointerdown', watch, { passive: true });
    document.addEventListener('visibilitychange', function () { if (document.hidden) left++; moved = Date.now(); });
    setInterval(tick, 1000);
  }
  /* others, in the dark: [left %, top %, width px] */
  var CROWD = {
    '.lit': [[6,8,96],[84,12,120],[15,30,60],[91,38,72],[3,52,110],[80,60,64],[12,76,130],[70,86,80],[88,82,104],[40,3,56],[60,92,60],[28,90,72],[24,14,48],[72,4,66]],
    '.after': [[8,8,90],[70,4,120],[40,20,60],[86,30,76],[18,44,130],[58,40,70],[78,66,110],[4,74,64],[32,72,84],[50,60,50],[92,84,60],[62,84,96]]
  };
  var crowds = [], closing = null;
  function gather() {
    for (var sel in CROWD) {
      var home = document.querySelector(sel), list = [];
      CROWD[sel].forEach(function (c) {
        var e = make('div', 'peep', home);
        e.setAttribute('aria-hidden', 'true');
        e.style.left = 'min(' + c[0] + '%, calc(100% - var(--n) * var(--px)))'; e.style.top = c[1] + '%';
        var n = Math.round(c[2] / 8) * 2 + 1; e.style.setProperty('--n', n);
        var eye = drawEye(e, n, list.length % 3, false);
        eye.el = e; eye.hole = e; eye.turn = 1; eye.small = true;
        list.push(e);
        gazes.push(eye);
      });
      crowds.push({ home: home, list: list, n: 0 });
    }
    closing = make('div', 'closing', document.body);
    closing.setAttribute('aria-hidden', 'true');
  }
  var look = 0;
  function watch(e) {
    look = Date.now(); closing.style.setProperty('--dark', '0');
    gazes.forEach(function (g) {
      var r = g.hole.getBoundingClientRect(), dx = e.clientX - r.left - r.width / 2, dy = e.clientY - r.top - r.height / 2;
      var d = Math.max(1, Math.sqrt(dx * dx + dy * dy)), k = Math.min(1, d / 300) * g.unit * g.turn, cell = r.width / g.unit;
      g.ball.style.setProperty('--gx', (Math.round(dx / d * k * 0.12) * cell).toFixed(2) + 'px');
      g.ball.style.setProperty('--gy', (Math.round(dy / d * k * 0.04) * cell).toFixed(2) + 'px');
    });
  }
  function span(s) { var m = Math.floor(s / 60), r = s % 60; return (m ? m + (m === 1 ? ' minute' : ' minutes') + (r ? ' and ' : '') : '') + (r || !m ? r + (r === 1 ? ' second' : ' seconds') : ''); }
  function where() {
    var mid = window.innerHeight / 2, names = { censorship: 'the horizon', exposure: 'the exposure', cauchy: 'the equations', diagram: 'the diagram', witnesses: 'the witnesses', litany: 'the litany' };
    for (var id in names) { var r = document.getElementById(id).getBoundingClientRect(); if (r.top < mid && r.bottom > mid) return names[id]; }
    return '';
  }
  function tick() {
    if (document.hidden) return;
    var now = Date.now(), still = Math.round((now - moved) / 1000), i;
    /* the pointer has gone quiet: it looks back at the reader */
    if (now - look > 2500) gazes.forEach(function (g) { g.ball.style.setProperty('--gx', '0px'); g.ball.style.setProperty('--gy', '0px'); });
    /* they open one by one while the reader is among them, and shut when left */
    crowds.forEach(function (c) {
      var r = c.home.getBoundingClientRect(), near = r.top < window.innerHeight * 0.75 && r.bottom > window.innerHeight * 0.25;
      c.n = near ? Math.min(c.list.length, c.n + 1 + Math.floor(still / 3)) : 0;
      c.list.forEach(function (e, i) { e.classList.toggle('open', i < c.n); });
    });
    /* held still: the edges darken, the sound drops to the heartbeat, the eye comes nearer */
    var quiet = Math.min(still, Math.round((now - look) / 1000));
    closing.style.setProperty('--dark', quiet > 5 ? Math.min(0.8, (quiet - 5) * 0.05).toFixed(2) : '0');
    if (audio) audio.duck.gain.setTargetAtTime(still > 7 ? 0.06 : 1, audio.ctx.currentTime, still > 7 ? 1.2 : 0.25);
    gazes.forEach(function (g) {
      if (g.small) return;
      g.el.style.setProperty('--near', (1 + Math.min(0.5, Math.max(0, still - 5) * 0.03)).toFixed(3));
      var r = g.hole.getBoundingClientRect(), mid = r.top + r.height / 2;
      g.el.classList.toggle('open', mid > 0 && mid < window.innerHeight);
      g.dilate(Math.min(1, still / 24));
    });
    var at = where();
    if (at && still > stop.s) stop = { s: still, at: at };
    if (still === 9 || (still > 9 && still % 24 === 9)) {
      var pool = WHISPERS[Math.min(3, Math.floor(seen * 4))].filter(function (w) { return !said[w]; });
      if (pool.length) { var w = pool[Math.floor(Math.random() * pool.length)]; said[w] = 1; whisper.firstChild.textContent = w; whisper.classList.add('on'); }
    } else if (still % 24 === 18) whisper.classList.remove('on');
    var p = tally.children;
    p[0].textContent = 'You have been looking at it for ' + span(Math.round((now - start) / 1000)) + '.';
    p[1].textContent = stop.s > 4 ? 'You stopped longest at ' + stop.at + ': ' + span(stop.s) + '.' : 'You never stopped for long. It noticed that too.';
    p[2].textContent = left ? 'You looked away ' + (left === 1 ? 'once' : left + ' times') + '.' : 'You have not looked away.';
    p[3].textContent = left ? 'It did not.' : 'It has not looked away either.';
  }

  /* a heartbeat under the drone, quickening with depth */
  function beat() {
    if (on && audio && audio.ctx.state === 'running') {
      [0, 0.24].forEach(function (d, i) {
        var t = audio.ctx.currentTime + 0.05 + d, o = audio.ctx.createOscillator(), g = audio.ctx.createGain();
        o.frequency.setValueAtTime(62, t); o.frequency.exponentialRampToValueAtTime(38, t + 0.16);
        g.gain.setValueAtTime(0.0001, t); g.gain.exponentialRampToValueAtTime((i ? 0.5 : 0.8) * (0.35 + seen * 0.65), t + 0.02); g.gain.exponentialRampToValueAtTime(0.0001, t + 0.24);
        o.connect(g); g.connect(audio.master); o.start(t); o.stop(t + 0.3);
      });
    }
    setTimeout(beat, 1250 - seen * 550);
  }

  /* ---- main ---- */
  function update() {
    var max = Math.max(1, root.scrollHeight - again.offsetHeight - tally.offsetHeight - window.innerHeight);
    var p = Math.min(1, Math.max(0, window.scrollY / max));
    if (p > seen) { seen = p; recorrupt(); tuneAudio(seen); }
    root.style.setProperty('--decay', seen.toFixed(4));
    for (var i = 1; i <= N; i++) root.classList.toggle('d' + i, seen >= i / (N + 1));
    lean(p);
  }
  collect();
  unsettle();
  awaken();
  gather();
  remember();
  beat();
  window.addEventListener('scroll', function () { moved = Date.now(); whisper.classList.remove('on'); update(); }, { passive: true });
  window.addEventListener('resize', update);
  update();
  tick();
})();
