/* The yellow start button over the poster. Without this file the video's own controls still work. */
(function () {
  'use strict';
  var film = document.getElementById('film'), start = document.getElementById('start');
  if (!film || !start) return;
  start.hidden = false;
  film.controls = false;
  function begun() { start.hidden = true; film.controls = true; }
  start.addEventListener('click', function () {
    begun();
    film.focus();
    var p = film.play();
    if (p && p.catch) p.catch(function () { /* the controls are showing, so it can be started there */ });
  });
  film.addEventListener('play', begun);
})();
