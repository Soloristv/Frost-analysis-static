(function () {
  var SVG = '<svg xmlns="http://www.w3.org/2000/svg" viewBox="180 213 361 274" aria-hidden="true" focusable="false" style="width:100%;height:100%;display:block">'
          + '<g fill="currentColor">'
          + '<path d="M185 408L216 285C225 246 255 218 304 218H536L456 299C441 314 427 326 399 326H285C266 326 254 333 242 346Z"/>'
          + '<path d="M292 387H414L338 466C326 478 316 482 298 482H195Z"/>'
          + '</g></svg>';
  document.querySelectorAll('[data-logo]').forEach(function (el) {
    var span = document.createElement('span');
    span.className = 'logo-mark ' + (el.className || '');
    span.setAttribute('aria-label', el.getAttribute('alt') || '');
    span.innerHTML = SVG;
    el.replaceWith(span);
  });
})();
