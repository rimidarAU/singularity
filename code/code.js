/* Shows each program when it is opened. The text comes straight from the file the simulation uses, so the two can't differ. */
document.querySelectorAll('details').forEach(function (d) {
  d.addEventListener('toggle', function () {
    if (!d.open || d.done) return;
    var out = d.querySelector('pre'); d.done = true;
    fetch(d.dataset.src).then(function (r) { if (!r.ok) throw 0; return r.text(); }).then(function (t) { out.textContent = t; })
      .catch(function () { d.done = false; out.textContent = 'This file didn’t load. Close and open it to try again, or use the download link.'; });
  });
});
