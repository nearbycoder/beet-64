'use strict';

const $ = selector => document.querySelector(selector);
const all = selector => [...document.querySelectorAll(selector)];
const make = (tag, className, text) => {
  const node = document.createElement(tag);
  if (className) node.className = className;
  if (text) node.textContent = text;
  return node;
};

const menu = $('#menu');
const narrow = matchMedia('(max-width: 760px)');
function setMenu(open = false) {
  menu.hidden = !narrow.matches;
  menu.setAttribute('aria-expanded', String(open));
  menu.setAttribute('aria-label', open ? 'Close navigation' : 'Open navigation');
  $('#navigation').classList.toggle('open', open);
}
menu.onclick = () => {
  const open = menu.getAttribute('aria-expanded') !== 'true';
  setMenu(open);
  if (open) $('#navigation a').focus({preventScroll: true});
};
$('#navigation').addEventListener('focusout', event => {
  if (event.relatedTarget && !event.currentTarget.contains(event.relatedTarget) && event.relatedTarget !== menu) setMenu();
});
narrow.addEventListener('change', () => setMenu());
document.addEventListener('click', event => {
  if (!menu.contains(event.target)) setMenu();
});
document.addEventListener('keydown', event => {
  if (event.key === 'Escape' && menu.getAttribute('aria-expanded') === 'true') {
    setMenu();
    menu.focus();
  }
});
setMenu();

for (const dialog of all('dialog')) {
  dialog.querySelector('.close').onclick = () => dialog.close();
  dialog.onclick = event => {
    if (event.target === dialog) dialog.close();
  };
}

// Assign the source on a user gesture so the trailer costs nothing on page load.
const trailer = $('#trailer');
const video = $('video');
$('#watch').onclick = event => {
  if (!trailer.showModal || event.ctrlKey || event.metaKey || event.shiftKey) return;
  event.preventDefault();
  trailer.showModal();
  if (!video.src) video.src = event.currentTarget.href;
  video.play().catch(() => { /* Native controls remain available. */ });
};
trailer.addEventListener('close', () => {
  video.pause();
  video.currentTime = 0;
});

// Each spread has one, two or three pictures, depending on the display.
const exhibit = $('.exhibit');
const paintings = $('#paintings');
const dots = $('.pages');
const course = $('#course');
const single = matchMedia('(max-width: 600px)');
const double = matchMedia('(max-width: 940px)');
const count = worlds.length;
const padded = i => String(i + 1).padStart(2, '0');
const picture = i => 'media/worlds/' + padded(i) + '.webp';
let first = 0;
let size;
let current = 0;

function spread(index, focus = false) {
  first = Math.floor(((index % count + count) % count) / size) * size;
  const end = Math.min(first + size, count);
  paintings.replaceChildren();
  for (let i = first; i < end; i++) {
    const button = make('button', 'painting');
    const frame = make('span', 'frame');
    const image = new Image(1200, 675);
    image.alt = '';
    image.draggable = false;
    image.src = picture(i);
    frame.append(image, make('span', 'number', padded(i)));
    button.append(frame, make('span', 'painting-name', worlds[i].name));
    button.setAttribute('aria-label', 'World ' + (i + 1) + ', ' + worlds[i].name);
    button.setAttribute('aria-haspopup', 'dialog');
    button.onclick = () => showWorld(i);
    paintings.append(button);
  }
  for (const [i, dot] of [...dots.children].entries()) {
    if (i * size === first) dot.setAttribute('aria-current', 'true');
    else dot.removeAttribute('aria-current');
  }
  $('.range').textContent = (size === 1 ? first + 1 : (first + 1) + '–' + end) + ' of ' + count;
  if (focus) paintings.firstElementChild.focus({preventScroll: true});
}

function resizeGallery() {
  size = single.matches ? 1 : double.matches ? 2 : 3;
  dots.replaceChildren();
  if (size > 1) {
    for (let i = 0; i < count; i += size) {
      const dot = make('button');
      dot.setAttribute('aria-label', 'Show worlds ' + (i + 1) + ' to ' + Math.min(i + size, count));
      dot.onclick = () => spread(i);
      dots.append(dot);
    }
  }
  spread(first);
}
single.addEventListener('change', resizeGallery);
double.addEventListener('change', resizeGallery);
$('#previous').onclick = () => spread(first - size);
$('#next').onclick = () => spread(first + size);
function horizontalKeys(element, move) {
  element.addEventListener('keydown', event => {
    if (event.key !== 'ArrowLeft' && event.key !== 'ArrowRight') return;
    event.preventDefault();
    move(event.key === 'ArrowLeft' ? -1 : 1);
  });
}
horizontalKeys(exhibit, delta => {
  const onPicture = paintings.contains(document.activeElement);
  spread(first + delta * size, onPicture);
  if (dots.contains(document.activeElement)) dots.children[first / size].focus();
});

function swipe(element, move) {
  let start;
  function horizontal(touch, threshold) {
    if (!start) return 0;
    const dx = touch.clientX - start.clientX;
    const dy = touch.clientY - start.clientY;
    return Math.abs(dx) > Math.max(threshold, 1.6 * Math.abs(dy)) ? dx : 0;
  }
  element.addEventListener('touchstart', event => {
    start = event.touches.length === 1 ? event.touches[0] : null;
  }, {passive: true});
  // Claim horizontal movement before the browser starts a fling. A vertical
  // scroll or a pinch still belongs to the browser.
  element.addEventListener('touchmove', event => {
    if (event.cancelable && horizontal(event.touches[0], 9)) event.preventDefault();
  }, {passive: false});
  element.addEventListener('touchend', event => {
    const dx = horizontal(event.changedTouches[0], 48);
    if (dx) {
      if (event.cancelable) event.preventDefault();
      move(dx < 0 ? 1 : -1);
    }
    start = null;
  }, {passive: false});
  element.addEventListener('touchcancel', () => { start = null; });
}
swipe(paintings, delta => spread(first + delta * size));
resizeGallery();
exhibit.hidden = false;

function showWorld(index) {
  current = (index + count) % count;
  const world = worlds[current];
  $('#vista').src = picture(current);
  $('#gallery-label').textContent = world.wing + ' Gallery';
  $('#course-name').textContent = world.name;
  $('#seed-count').textContent = world.seeds + ' seeds';
  $('#flag-count').textContent = world.checkpoints + ' checkpoints';
  $('#rescues').replaceChildren(...world.rescues.map(name => make('li', '', name)));
  $('#guardian').hidden = !world.guardian;
  if (world.guardian) {
    $('#guardian img').src = 'media/guardians/' + padded(current) + '.webp';
    $('#guardian span').textContent = current % 4 === 3 ? 'Boss' : 'Miniboss';
    $('#guardian strong').textContent = world.guardian;
  }
  $('#position').textContent = 'World ' + padded(current) + ' / ' + count;
  if (!course.open) course.showModal();
  course.scrollTop = 0;
}
$('.album .previous').onclick = () => showWorld(current - 1);
$('.album .next').onclick = () => showWorld(current + 1);
horizontalKeys(course, delta => showWorld(current + delta));
swipe($('#vista'), delta => showWorld(current + delta));
course.addEventListener('close', () => {
  if (current < first || current >= first + size) spread(current);
  paintings.children[current - first].focus({preventScroll: true});
});

// Strings in brackets are keyboard keys. Numbers select the game's button atlas.
const glyphs = {
  0:'A', 1:'B', 2:'X', 3:'Y', 4:'Left bumper', 5:'Right bumper', 6:'Left stick',
  7:'Right stick', 8:'Press right stick', 9:'D-pad', 11:'Menu', 12:'Jump', 13:'Dash',
  14:'Slam', 15:'Focus', 16:'Camera', 17:'Map', 18:'Pause', 20:'Left thumb',
  23:'Left trigger', 24:'Right trigger'
};
const schemes = {
  keys: 'Beet in Aurora Ascent with keyboard prompts.',
  xbox: 'An Xbox controller prompt in front of the first painting.',
  touch: 'On-screen controls in Sunwheel Farm on a Windows touchscreen.'
};
const controls = [
  ['Move', ['[W]','[A]','[S]','[D]'], [6,'Left stick'], [20,'Left thumb']],
  ['Look around', ['Mouse or arrows'], [7,'Right stick'], ['Swipe on the right']],
  ['Zoom', ['Mouse wheel'], [9,'Up or down'], ['Pinch on the right']],
  ['Jump / wall kick', ['[Space]'], [0,'or',5], [12,'Jump']],
  ['Dash', ['[Shift]','or left click'], [2,'or',24], [13,'Dash']],
  ['Slam in midair', ['[C]','or right click'], [1], [14,'Slam']],
  ['Face objective', ['Hold','[F]'], ['Hold',3,'or',23], ['Hold',15,'Focus']],
  ['Center camera', ['[R]'], [8,'Press right stick'], [16,'Camera']],
  ['Map / journal', ['[M]'], [4], [17,'Map']],
  ['Pause', ['[Esc]','or','[P]'], [11,'Menu'], [18,'Pause']]
];
function token(value) {
  if (typeof value === 'string') {
    return value.startsWith('[') ? make('kbd','',value.slice(1,-1)) : make('span','',value);
  }
  const icon = make('span', 'glyph');
  icon.setAttribute('role', 'img');
  icon.setAttribute('aria-label', glyphs[value]);
  icon.style.setProperty('--x', (value % 8) * 100 / 7 + '%');
  icon.style.setProperty('--y', Math.floor(value / 8) * 100 / 3 + '%');
  return icon;
}
const tabs = all('[role=tab]');
function chooseTab(index) {
  const id = tabs[index].id;
  tabs.forEach((tab, i) => {
    tab.setAttribute('aria-selected', String(i === index));
    tab.tabIndex = i === index ? 0 : -1;
  });
  $('#bindings').setAttribute('aria-labelledby', id);
  const list = make('dl');
  for (const row of controls) {
    const group = make('div', 'bind');
    const keys = make('dd');
    keys.append(...row[index + 1].map(token));
    group.append(make('dt','',row[0]),keys);
    list.append(group);
  }
  $('#bindings').replaceChildren(list);
  $('#hud').src = 'media/' + id + '.webp';
  $('#hud').alt = schemes[id];
}
tabs.forEach((tab, index) => tab.onclick = () => chooseTab(index));
horizontalKeys($('[role=tablist]'), delta => {
  const next = (tabs.indexOf(document.activeElement) + delta + tabs.length) % tabs.length;
  chooseTab(next);
  tabs[next].focus();
});
chooseTab(0);
$('.inputs').hidden = false;
