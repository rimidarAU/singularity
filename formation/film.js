/* Play button, "watch this part" links and the star slider. Without this file the film's own controls still work. */
(function () {
  'use strict';
  function el(id) { return document.getElementById(id); }
  var film = el('film'), play = el('play'), hero = document.querySelector('.hero');
  document.documentElement.classList.add('js');
  play.hidden = false;
  film.controls = false;
  function begun() { hero.classList.add('on'); film.controls = true; }
  function start(at) {
    begun();
    if (at !== undefined) film.currentTime = at;
    var p = film.play();
    if (p && p.catch) p.catch(function () { /* the controls are showing, so it can be started there */ });
  }
  play.addEventListener('click', function () { start(); film.focus(); });
  film.addEventListener('play', begun);
  document.querySelectorAll('.watch').forEach(function (a) {
    a.addEventListener('click', function (e) {
      e.preventDefault();
      start(Number(a.dataset.at));
      hero.scrollIntoView();
      film.focus({ preventScroll: true });
    });
  });

  var mass = el('mass'), balls = document.querySelectorAll('.ball img'), light = el('light');
  function show() {
    var m = Number(mass.value), r;
    if (m < 8) r = ['White dwarf', 'No. The star is too light for its core to collapse. It sheds its outer layers and leaves a small, hot ember.'];
    else if (m < 18) r = ['Neutron star', 'Probably not. The core collapses, but it usually stops as a city-sized ball of neutrons.'];
    else if (m < 23) r = ['Too close to call', 'Stars near 20 Suns can go either way, and astronomers are still working out why.'];
    else r = ['Black hole', 'Most likely. Enough mass is usually left that nothing can stop the collapse.'];
    el('suns').textContent = m + (m === 1 ? ' Sun' : ' Suns');
    el('end').textContent = r[0];
    el('why').textContent = r[1];
    var size = 'scale(' + (0.12 + 0.88 * Math.pow(m / 50, 0.6)).toFixed(3) + ')';
    balls.forEach(function (b) { b.style.transform = size; });
    light.style.opacity = Math.max(0, 1 - (m - 1) / 5).toFixed(2); // light stars are yellow-white, heavy ones blue-white
  }
  mass.addEventListener('input', show);
  show();
})();
