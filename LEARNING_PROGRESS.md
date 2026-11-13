# Learning Progress

Stand: 2026-11-13

## Aktueller Meilenstein
- Phase: Erster Netzwerk-Meilenstein funktional erreicht: socket(), bind(), listen() und explizite Freigabe.
- Aktuelle Aufgabe: Unterschied zwischen CMake-Build und direktem Compileraufruf verstehen: Sprachstandard, Quelldateien sowie Kompilieren und Linken.
- Erwartetes Ergebnis: Den Terminalbuild mit C++20 und allen benötigten Implementierungsdateien ausführen können; Deklaration im Header von Definition in einer .cpp-Datei unterscheiden.
- Repository-Befund: Nutzer hat eigeninitiativ eine Socket-Klasse mit Konstruktor, getFD() und schließendem Destruktor in Socket.h/Socket.cpp eingeführt. main.cpp enthält inzwischen accept() und recv(); diese Erweiterungen wurden in dieser Sitzung nicht zur Laufzeit geprüft. CMake baut main.cpp und Socket.cpp mit C++20. Korrigierter direkter Build mit `g++ -std=c++20 main.cpp Socket.cpp -o <temporäre Datei>` erfolgreich, Exit 0 ohne Compiler-Ausgabe. Kein Anwendungscode geändert.

## Abgeschlossene Aufgaben
- Erste Socket-Aufgabe abgeschlossen, mit konzeptionellen Hinweisen (höchste Stufe 2): IPv4-TCP-Socket erzeugen, Rückgabewert prüfen, Descriptor ausgeben und explizit schließen. Nach Review eigenständig fehlende Freigabe sowie anschließend Fehlerpfad und Exit-Status korrigiert. Kein Lösungscode vorgegeben.
- Adressvorbereitung und Bindung an 127.0.0.1:8080 umgesetzt. Pointer-Argument und Portdarstellung nach Hinweisen korrigiert. Nutzer hat bind()-Fehlerprüfung ergänzt und anschließend die fehlende explizite Socket-Freigabe im Fehlerpfad selbst korrigiert. Freier und belegter Port erneut zur Laufzeit geprüft. Teilaufgabe lokale Bindung samt Freigabe abgeschlossen; Ergebnisprüfung von inet_pton() bleibt offen.
- listen()-Schritt selbst implementiert, ohne vorgegebenen Lösungscode: nach bind() Bereitschaft herstellen, Rückgabewert prüfen, Erfolg ausgeben und Socket schließen. Build und Erfolgsfall zur Laufzeit geprüft. listen()-Fehlerfall nicht ausgeführt; Verständnis von backlog noch nicht nachgewiesen.
- Lesbare IPv4-/Portausgabe funktioniert. std::array, .data(), .size() und inet_ntop()-Fehlerprüfung nach ausdrücklich angefordertem Codebeispiel übernommen. Mit deutlicher Anleitung umgesetzt; Verständnis noch nicht eigenständig belegt. Erfolgsfall gebaut und ausgeführt.
- Erster Netzwerk-Meilenstein funktional abgeschlossen; Erfolgsfall erneut gebaut und ausgeführt. Hinweise aus dem Review zu Includes, benanntem Protokoll und erfolgreicher Freigabe übernommen. Vollständige Fehlerbehandlung der Adressumwandlung noch offen.
- Frühere inet_pton()-Selbstinitialisierung nach Erklärung korrigiert: if-Initialisierung und Bedingung nun getrennt, Rückgabewerte 0 und -1 erfasst. Socket-Erzeugung wird inzwischen vor der Adressvorbereitung geprüft.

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
- Auf ausdrücklichen Wunsch die relevanten Punkte aus LearnCpp 12.7, 17.7, 17.8 und 17.10 zusammengefasst: Pointervariable und Zielspeicher, & und *, Array-Speicher und Kapazität, Array-to-pointer conversion sowie Nullterminierung und Textausgabe. Noch kein neuer Verständnissnachweis; aktuelle Lese-/Grundlagenphase bleibt bestehen.

## Wissenslücken und offene Nachweise
- `socket()`, Prüfung auf -1, Erfolgs-/Fehlerstatus und bedingtes `close()` im Code korrekt angewendet. Der Fehlerpfad wurde bisher nicht zur Laufzeit ausgeführt.
- Ressourcenbesitz nach Korrektur korrekt umgesetzt. Nutzer sagt selbst korrekt voraus, dass `close(-1)` fehlschlägt, und fragt nach der dokumentierten Begründung. Fundstellen erläutert: `socket(2)` RETURN VALUES sowie `close(2)` ERRORS/EBADF und RETURN VALUES. Eigenständiges Verknüpfen dieser Angaben noch nicht nachgewiesen.
- Benannten Protokollwert IPPROTO_TCP nach Quellenhinweis inzwischen eingesetzt; frühere Protokollnummer 6 ersetzt.
- Buffer-/Textausgabe funktioniert nach angefordertem Beispiel; eigenständige Beherrschung unbestätigt. Eigene Socket-Klasse sowie accept()/recv() inzwischen vorhanden, aber noch nicht inhaltlich vollständig überprüft. Kopier-/Ownership-Regeln der Socket-Klasse und praktische Client-Kommunikation noch nicht als verstanden bestätigt.
- Aktuelle Wissenslücke: Header-Deklarationen versus verlinkte Methodendefinitionen und Unterschiede der Build-Konfiguration. Terminalbefehl kompilierte nur main.cpp und forderte C++20 nicht an. Lokales g++ ist Apple Clang 21, nicht GNU GCC.

## Benötigte Unterstützung
- Hilfen bisher: Manpage-Navigation und Quellen für Header, Bedeutung von sockaddr/sockaddr_in, fest vorgegebene Arraylänge von sin_zero, Objekt versus Pointer sowie Grenzen von static_cast und vorgesehene Pointer-Umwandlung per reinterpret_cast.
- Höchste Hinweisstufe: 4. Auf ausdrückliche Nachfrage Beispiele zur leeren sockaddr_in-Initialisierung sowie zum std::array-Ausgabeblock mit inet_ntop()-Fehlerprüfung gezeigt. Keine vollständige Serverimplementierung vorgegeben; eigenständige Beherrschung dieser Beispiele noch nicht nachgewiesen.

## Nächste empfohlene Aufgabe
- Zuerst den Build-Unterschied anhand des vorhandenen Projekts einordnen: CMake verwendet C++20 und beide .cpp-Dateien; der ursprüngliche Terminalaufruf nicht.
- Erfolgsnachweis: korrigierter Terminalbuild kompiliert und linkt ohne Meldungen. Daraus noch kein eigenständiges Verständnis des Übersetzungsmodells ableiten.
- Danach bei gewünschter Review den Ressourcenbesitz der selbst begonnenen Socket-Klasse und deren Lebensdauer untersuchen; keine Klasse für den Nutzer implementieren oder refaktorieren.
- accept()/recv() nicht erneut als unbegonnen behandeln, aber erst nach Code-/Laufzeitprüfung als abgeschlossene Lernaufgaben einordnen.

## Zusammenarbeit
- Deutsch; eine überschaubare Programmieraufgabe pro Schritt.
- Explizite Nutzerpräferenz: Aufgaben nur mit Ziel, Kontext im HTTP-Server-Aufbau und beobachtbaren Prüfkriterien stellen. Keine Datentypen, konkreten APIs, Umsetzungsschritte oder Lösungshinweise vorgeben. Solche Hilfen nur auf ausdrückliche Nachfrage geben. Die frühere Vorgabe von std::uint16_t und htons()/ntohs() war zu detailliert.
- Keine Änderungen an Anwendungscode ohne ausdrücklichen Auftrag. Lernfortschritt darf gepflegt werden.
- Fortschritt aus dem aktuellen Checkout verwenden; Synchronisierung und Versionsverwaltung bleiben beim Nutzer.
