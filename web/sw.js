// Offline cache: the app is a handful of static files. Bump CACHE on every release.
const CACHE = "takt-0.7.1";
const FILES = ["./", "index.html", "voice.wasm", "manifest.webmanifest", "icon-180.png", "icon-192.png", "icon-512.png"];

self.addEventListener("install", e => {
  e.waitUntil(caches.open(CACHE).then(c => c.addAll(FILES)).then(() => self.skipWaiting()));
});
self.addEventListener("activate", e => {
  e.waitUntil(caches.keys()
    .then(keys => Promise.all(keys.filter(k => k !== CACHE).map(k => caches.delete(k))))
    .then(() => self.clients.claim()));
});
// Network first, so updates arrive when online. The cached copy steps in when offline, when the server
// answers with an error, or when the connection is too slow (e.g. in the gym).
const PATIENCE_MS = 2000;

/** Fetches the whole file and keeps it for later. Error pages are passed on but never stored. */
async function fromNetwork(request) {
  const res = await fetch(request);
  if (res.ok) {
    const copy = res.clone();
    try { await (await caches.open(CACHE)).put(request, copy); } catch {} // e.g. storage full: the page still loads
  }
  return res;
}
async function respond(request, network) {
  const cached = await caches.match(request);
  if (!cached) return network;
  return Promise.race([
    network.then(res => (res.ok ? res : cached), () => cached),
    new Promise(resolve => setTimeout(resolve, PATIENCE_MS, cached)),
  ]);
}
self.addEventListener("fetch", e => {
  if (e.request.method !== "GET") return;
  const network = fromNetwork(e.request);
  // A slow answer still updates the cache after the cached copy was served.
  e.waitUntil(network.catch(() => {}));
  e.respondWith(respond(e.request, network));
});
