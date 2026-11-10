# Learning Progress

Stand: 2026-11-10

## Aktueller Meilenstein
- Phase: Woche 1, Grundlagen von POSIX-Sockets.
- Aktuelle Aufgabe: Serverarbeit kurz pausieren und C++-Grundlagen zu Pointer, vorhandenem Zeichenspeicher und C-Zeichenketten anhand gezielter Quellen wiederholen.
- Erwartetes Ergebnis: Pointervariable, ihre Adresse und den Speicher hinter einem gültigen Pointer unterscheiden; verstehen, welche Speicherkapazität ein Zielbuffer benötigt.
- Repository-Befund: Letzter gelesener Code deklariert einen uninitialisierten const-char-Pointer und übergibt dessen Adresse per reinterpret_cast als Zielbuffer von inet_ntop(). Dies stellt keinen geeigneten Textspeicher bereit und kann Speicher überschreiben. Dieser Stand wurde wegen undefinierten Verhaltens nicht ausgeführt. Der zuvor geprüfte listen()-Schritt funktionierte.

## Abgeschlossene Aufgaben
- Erste Socket-Aufgabe abgeschlossen, mit konzeptionellen Hinweisen (höchste Stufe 2): IPv4-TCP-Socket erzeugen, Rückgabewert prüfen, Descriptor ausgeben und explizit schließen. Nach Review eigenständig fehlende Freigabe sowie anschließend Fehlerpfad und Exit-Status korrigiert. Kein Lösungscode vorgegeben.
- Adressvorbereitung und Bindung an 127.0.0.1:8080 umgesetzt. Pointer-Argument und Portdarstellung nach Hinweisen korrigiert. Nutzer hat bind()-Fehlerprüfung ergänzt und anschließend die fehlende explizite Socket-Freigabe im Fehlerpfad selbst korrigiert. Freier und belegter Port erneut zur Laufzeit geprüft. Teilaufgabe lokale Bindung samt Freigabe abgeschlossen; Ergebnisprüfung von inet_pton() bleibt offen.
- listen()-Schritt selbst implementiert, ohne vorgegebenen Lösungscode: nach bind() Bereitschaft herstellen, Rückgabewert prüfen, Erfolg ausgeben und Socket schließen. Build und Erfolgsfall zur Laufzeit geprüft. listen()-Fehlerfall nicht ausgeführt; Verständnis von backlog noch nicht nachgewiesen.

## Nachgewiesen beherrschte Konzepte
- Noch keine durch eigenen Code oder Erklärungen nachgewiesen.

## Vorwissen und besprochene Konzepte
- Selbstauskunft: Java-Backend-Erfahrung; LearnCpp Kapitel 17.5; Beej Kapitel 4 abgeschlossen.
- Bereits besprochen laut Nutzer: Zweck eines Sockets; File Descriptors als prozesslokale Kennungen für Kernel-Ressourcen; IPv4/AF_INET; SOCK_STREAM/TCP; Rollen von socket(), bind(), listen() und accept().
- Diese Angaben belegen Kontakt mit den Themen, noch keine sichere Anwendung oder Beherrschung.
- Auf Wunsch visuell erläutert: HTTP-Request/Response zwischen Browser und Server; TCP transportiert Bytes, das Serverprogramm interpretiert HTTP. Verständnis noch nicht überprüft; aktuelle Socket-Aufgabe bleibt unverändert.
- Manpage-Querverweise erklärt: `protocols(5)` bedeutet Seite `protocols` in Abschnitt 5; Aufruf `man 5 protocols`. Verständnis noch nicht separat überprüft.
- Network Byte Order und htons()/ntohs() erläutert. htons() wird inzwischen verwendet; Verständnis und Rückumwandlung nicht separat nachgewiesen.
- Trennung socket()/bind()/listen()/accept() erläutert, nachdem der Nutzer Socket-Erzeugung mit Verbindungsaufbau verwechselt hatte. Bindung wird jetzt praktisch erprobt; Verständnis der späteren Schritte noch offen.

## Wissenslücken und offene Nachweise
- `socket()`, Prüfung auf -1, Erfolgs-/Fehlerstatus und bedingtes `close()` im Code korrekt angewendet. Der Fehlerpfad wurde bisher nicht zur Laufzeit ausgeführt.
- Ressourcenbesitz nach Korrektur korrekt umgesetzt. Nutzer sagt selbst korrekt voraus, dass `close(-1)` fehlschlägt, und fragt nach der dokumentierten Begründung. Fundstellen erläutert: `socket(2)` RETURN VALUES sowie `close(2)` ERRORS/EBADF und RETURN VALUES. Eigenständiges Verknüpfen dieser Angaben noch nicht nachgewiesen.
- `PF_INET` und Protokollnummer 6 funktionieren im geprüften Aufbau. `IPPROTO_TCP` wurde erklärt, aber noch nicht verwendet; kein Hindernis für den Abschluss dieser Aufgabe.
- Nutzer versteht die Erklärung des Zielbuffers noch nicht und bittet ausdrücklich um C++-Lesequellen. Nachweisbare Lücke: Pointervariable versus beschreibbarer Zielspeicher; &pointer versus gespeicherte Adresse; C-Zeichenketten und Nullterminierung. Array-to-pointer conversion als relevante Voraussetzung ebenfalls offen. inet_pton()-Ergebnisprüfung bleibt offen; accept() noch nicht begonnen.

## Benötigte Unterstützung
- Hilfen bisher: Manpage-Navigation und Quellen für Header, Bedeutung von sockaddr/sockaddr_in, fest vorgegebene Arraylänge von sin_zero, Objekt versus Pointer sowie Grenzen von static_cast und vorgesehene Pointer-Umwandlung per reinterpret_cast.
- Höchste Hinweisstufe: 4, auf direkte Nachfrage minimales Beispiel zur leeren Initialisierung eines sockaddr_in-Objekts. Übrige Korrekturen nach konzeptionellen Hinweisen selbst umgesetzt; keine komplette Socket-/bind()-Implementierung vorgegeben.

## Nächste empfohlene Aufgabe
- Zuerst gezielt LearnCpp 12.7 lesen: Address-of, Dereference, Pointers und Pointer initialization. Noch keine neue Serverfunktion beauftragen.
- Anschließender Lesepfad: 17.7 C-style arrays (Deklaration und Speichergröße), 17.8 Array-to-pointer conversions, 17.10 C-style strings (Definition, Nullterminierung und Ausgabe). Nicht alle Kapitel vollständig auf einmal verlangen.
- Passung: Nutzer nennt Lernstand 17.5; diese C-Array-/String-Themen liegen im angegebenen Lernpfad noch danach. Schwierigkeit reduzieren und fehlende Grundlagen vor der ursprünglichen Ausgabeaufgabe festigen.
- Danach zur sicheren Textausgabe von 127.0.0.1:8080 zurückkehren. Keine vollständige inet_ntop()-Umsetzung vorgeben; Verständnis nicht aus dem bloßen Lesen ableiten.

## Zusammenarbeit
- Deutsch; eine überschaubare Programmieraufgabe pro Schritt.
- Explizite Nutzerpräferenz: Aufgaben nur mit Ziel, Kontext im HTTP-Server-Aufbau und beobachtbaren Prüfkriterien stellen. Keine Datentypen, konkreten APIs, Umsetzungsschritte oder Lösungshinweise vorgeben. Solche Hilfen nur auf ausdrückliche Nachfrage geben. Die frühere Vorgabe von std::uint16_t und htons()/ntohs() war zu detailliert.
- Keine Änderungen an Anwendungscode ohne ausdrücklichen Auftrag. Lernfortschritt darf gepflegt werden.
- Fortschritt aus dem aktuellen Checkout verwenden; Synchronisierung und Versionsverwaltung bleiben beim Nutzer.
