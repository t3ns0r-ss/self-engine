// Drag handles for the two side panels: the content tree (left sidebar) and "On this page" (right
// panel). Widths are a per-device preference, so they are not part of the progress export.
// The CSS is in src/styles/layout.css; public/layout-init.js applies saved widths before first paint.
import { read, write } from './storage';

const KEY = 'cp:v1:layout';
const MIN = 192; // 12rem, as in layout.css
const MAX_SHARE = 0.35; // 35vw, as in layout.css
const STEP = 16;

type Side = 'nav' | 'toc';
type Layout = Partial<Record<Side, number>>;

const root = document.documentElement;
const clamp = (w: number) => Math.round(Math.max(MIN, Math.min(w, window.innerWidth * MAX_SHARE)));

function apply(side: Side, width: number | null) {
  if (width === null) {
    root.removeAttribute(`data-cp-${side}`);
    root.style.removeProperty(`--cp-${side}-user`);
  } else {
    root.setAttribute(`data-cp-${side}`, '');
    root.style.setProperty(`--cp-${side}-user`, `${width}px`);
  }
}

function save(side: Side, width: number | null) {
  const stored = read<Layout | null>(KEY, null) ?? {};
  if (width === null) delete stored[side];
  else stored[side] = width;
  write(KEY, stored);
}

function makeHandle(side: Side, panel: HTMLElement, parent: HTMLElement, label: string) {
  const handle = document.createElement('div');
  handle.className = `cp-resize cp-resize-${side} print:hidden`;
  handle.tabIndex = 0;
  handle.title = `${label}: drag to resize, double-click to reset`;
  handle.setAttribute('role', 'separator');
  handle.setAttribute('aria-orientation', 'vertical');
  handle.setAttribute('aria-label', label);

  const current = () => Math.round(panel.getBoundingClientRect().width);
  const report = () => handle.setAttribute('aria-valuenow', String(current()));
  const set = (w: number | null) => {
    apply(side, w === null ? null : clamp(w));
    report();
  };
  // The left panel grows as the pointer moves right, the right panel as it moves left.
  const widthAt = (x: number) => (side === 'nav' ? x : root.clientWidth - x);

  let offset: number | null = null; // pointer distance from the panel edge while dragging
  let moved: number | null = null;
  handle.addEventListener('pointerdown', (e) => {
    if (e.button !== 0) return;
    e.preventDefault();
    offset = current() - widthAt(e.clientX);
    moved = null;
    handle.setPointerCapture(e.pointerId);
    root.setAttribute('data-cp-resizing', '');
  });
  handle.addEventListener('pointermove', (e) => {
    if (offset === null) return;
    const w = widthAt(e.clientX) + offset;
    // A click without movement must not switch the page to a custom width.
    if (moved === null && Math.abs(w - current()) < 2) return;
    moved = clamp(w);
    set(moved);
  });
  const stop = () => {
    if (offset === null) return;
    offset = null;
    root.removeAttribute('data-cp-resizing');
    if (moved !== null) save(side, moved);
  };
  handle.addEventListener('pointerup', stop);
  handle.addEventListener('pointercancel', stop);
  handle.addEventListener('lostpointercapture', stop);

  const reset = () => {
    set(null);
    save(side, null);
  };
  handle.addEventListener('dblclick', reset);
  handle.addEventListener('keydown', (e) => {
    const grow = side === 'nav' ? 'ArrowRight' : 'ArrowLeft';
    const shrink = side === 'nav' ? 'ArrowLeft' : 'ArrowRight';
    if (e.key === 'Enter') reset();
    else if (e.key === grow || e.key === shrink) {
      const w = clamp(current() + (e.key === grow ? STEP : -STEP));
      set(w);
      save(side, w);
    } else return;
    e.preventDefault();
  });

  parent.appendChild(handle);
  report();
}

export function initResizablePanels() {
  const sidebar = document.getElementById('starlight__sidebar');
  if (sidebar) makeHandle('nav', sidebar, document.body, 'Content tree width');
  const toc = document.querySelector<HTMLElement>('.right-sidebar-container');
  if (toc) makeHandle('toc', toc, toc, 'On this page panel width');
}
