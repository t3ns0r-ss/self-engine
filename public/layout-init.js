// Applies saved panel widths before first paint (src/lib/layout.ts).
(function () {
  try {
    var saved = JSON.parse(localStorage.getItem('cp:v1:layout') || '{}') || {};
    ['nav', 'toc'].forEach(function (side) {
      if (typeof saved[side] !== 'number') return;
      document.documentElement.setAttribute('data-cp-' + side, '');
      document.documentElement.style.setProperty('--cp-' + side + '-user', saved[side] + 'px');
    });
  } catch (e) {}
})();
