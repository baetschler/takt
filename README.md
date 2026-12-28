# Calisthenics Timer

Intervall-Timer für Calisthenics, native iOS-App (SwiftUI, iOS 17+). Eigener Ersatz für Timer Plus.

Bis Version 0.6 hieß die App „Takt“. Der alte Name steckt noch in Repository, Webadresse, Xcode-Projekt,
Bundle-ID und den Speicherschlüsseln (`takt.*`) der Webapp. Das bleibt so, damit installierte Apps und
gespeicherte Workouts weiter funktionieren. Unter dem Icon steht die Kurzform „Calisthenics“.

- Workouts aus Blöcken, jeder Block mit Runden und Schritten (Übung/Pause)
- Pause zwischen Runden und nach jedem Block, Vorbereitungszeit
- Pieptöne in den letzten 3 Sekunden, Signal beim Phasenwechsel, deutsche Sprachansage mit der besten installierten Stimme (wählbar, mit Probehören)
  („Runde 2 von 4. Klimmzüge. 40 Sekunden“, „Pause. Danach Dips“)
- Läuft bei gesperrtem Bildschirm weiter und mischt sich über laufende Musik
- Display bleibt während des Trainings an
- Zurück/Überspringen/Pause, Tippen auf den Ring pausiert
- Workouts liegen lokal als JSON in der App, ohne Account und ohne Cloud

## Aufs iPhone bringen (kostenlose Apple-ID)

1. Xcode aus dem App Store installieren, einmal starten, iOS-Plattform laden lassen.
2. `Takt.xcodeproj` öffnen.
3. Xcode → Settings → Accounts: Apple-ID hinzufügen.
4. Target „Takt“ → Signing & Capabilities → Team: „(Persönliches Team)“ wählen.
   Ist die Bundle-ID schon vergeben, `ai.kaibachler.takt` leicht ändern.
5. iPhone per Kabel anschließen, oben als Ziel wählen, ⌘R.
6. Auf dem iPhone: Einstellungen → Datenschutz & Sicherheit → Entwicklermodus an (Neustart),
   dann Allgemein → VPN & Geräteverwaltung → dem Entwicklerzertifikat vertrauen.

Mit kostenloser Apple-ID läuft die App **7 Tage**. Danach startet sie nicht mehr: iPhone anschließen
und erneut ⌘R. Die Workouts bleiben dabei erhalten.

## Entwicklung

Das Xcode-Projekt wird aus `project.yml` erzeugt ([XcodeGen](https://github.com/yonaskolb/XcodeGen)).
Nach Änderungen an Dateien oder Einstellungen:

```bash
xcodegen generate
```

Version: `MARKETING_VERSION` in `project.yml`.

| Datei | Inhalt |
|---|---|
| `Models.swift` | Workout/Block/Step, Umwandlung in eine lineare Phasenliste |
| `WorkoutRunner.swift` | Timer-Engine (Enddatum-basiert, driftfrei) |
| `CueEngine.swift` | Töne (zur Laufzeit erzeugt), Sprachausgabe, Audio-Session für den Hintergrund |
| `WorkoutStore.swift` | Speichern als JSON |
| `*View.swift` | Oberfläche |

## Webapp (`web/`)

Dieselbe App als PWA (Progressive Web App), ohne Xcode und ohne 7-Tage-Signatur. Eine einzige
`index.html` plus Manifest, Service Worker (offline) und Icons. Gleiche Phasenlogik und Timer-Engine
wie in `Models.swift` / `WorkoutRunner.swift`, Töne und Ansagen per Web Audio.

Nur in der Webapp (ab 0.4.0): gesprochener Countdown „3, 2, 1“ am Ende jeder Phase (große Ziffer im Ring),
Verlauf aller Trainings, Bewertung (geschafft ja/nein, Härte 1–10). Ab 0.6.0 einmal pro Training auf dem
Abschluss-Screen statt nach jeder Übung. Countdown und Bewertung sind in den Einstellungen abschaltbar.

Lokal starten: `python3 -m http.server 8745 --directory web`, dann http://localhost:8745.
Aufs iPhone: statisch per HTTPS hosten (z. B. GitHub Pages), in Safari öffnen, Teilen → Zum Home-Bildschirm.
Bei jedem Release `CACHE` in `web/sw.js` und `VERSION` in `web/index.html` hochzählen.

Stimme: Ansagen und Countdown spricht ab 0.5.0 die eingebaute Stimme, ein deutscher Sprachsynthesizer (SVOX
Pico) als WebAssembly in `web/voice.wasm`. Quelltext und Bauanleitung liegen in `voice/`. Sie läuft über
Web Audio, das iOS mit der Musik anderer Apps mischt. Für Gerätestimmen (`speechSynthesis`, wählbar in
den Einstellungen) kann iOS die Musik anhalten, eine Webseite kann das nicht verhindern.

Grenzen gegenüber nativ: Bei gesperrtem Bildschirm oder im Hintergrund pausieren Töne und Ansagen (die
Zeit läuft korrekt weiter, das Display bleibt per Wake Lock an). Steht das iPhone auf lautlos, sind Töne
und die eingebaute Stimme stumm. Die Musik leiser stellen, während die App spricht, geht nur nativ. Workouts liegen im
Browser-Speicher, daher Export/Import als JSON in den Einstellungen.
