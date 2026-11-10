# Learning Progress

Stand: 2026-11-10

## Aktueller Meilenstein
- Phase: Woche 1, Grundlagen von POSIX-Sockets.
- Aktuelle Aufgabe: Lokale IPv4-Adresse für bind() vorbereiten und den Erfolg der Bindung zuverlässig feststellen. Nutzer hat die Adressvorbereitung selbst weitergeführt.
- Erwartetes Ergebnis: Bindung an 127.0.0.1:8080; Erfolg und Fehler erkennbar unterscheiden, bei Fehler mit Fehlerstatus enden und den erzeugten Socket freigeben.
- Repository-Befund: bind()-Ergebnis wird auf -1 geprüft; Fehler meldet `Binding didnt work` und Exit-Status 1. Erfolgsfall schließt den Socket und endet mit 0. Fehlerfall kehrt vor close(fd) zurück; explizite Freigabe fehlt dort. Build aktuell. Laufzeitprüfung: freier Port 8080 -> Exit 0, kein stderr; absichtlich belegter Port -> Exit 1 und genannte Fehlermeldung. Erfolgreiche Bindung damit nachgewiesen.

## Abgeschlossene Aufgaben
- Erste Socket-Aufgabe abgeschlossen, mit konzeptionellen Hinweisen (höchste Stufe 2): IPv4-TCP-Socket erzeugen, Rückgabewert prüfen, Descriptor ausgeben und explizit schließen. Nach Review eigenständig fehlende Freigabe sowie anschließend Fehlerpfad und Exit-Status korrigiert. Kein Lösungscode vorgegeben.
- Adressvorbereitung und Bindung an 127.0.0.1:8080 umgesetzt. Pointer-Argument und Portdarstellung nach Hinweisen korrigiert. Nutzer hat bind()-Fehlerprüfung ohne Lösungscode ergänzt. Freier und belegter Port zur Laufzeit geprüft; explizite Freigabe im bind()-Fehlerpfad noch offen.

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
- Noch offen: Im bind()-Fehlerpfad wird der gültige Socket nicht explizit geschlossen. Anders als beim socket()-Fehler besteht hier Ressourcenbesitz. Außerdem bleibt der Rückgabewert von inet_pton() ungeprüft.

## Benötigte Unterstützung
- Hilfen bisher: Manpage-Navigation und Quellen für Header, Bedeutung von sockaddr/sockaddr_in, fest vorgegebene Arraylänge von sin_zero, Objekt versus Pointer sowie Grenzen von static_cast und vorgesehene Pointer-Umwandlung per reinterpret_cast.
- Höchste Hinweisstufe: 4, auf direkte Nachfrage minimales Beispiel zur leeren Initialisierung eines sockaddr_in-Objekts. Übrige Korrekturen nach konzeptionellen Hinweisen selbst umgesetzt; keine komplette Socket-/bind()-Implementierung vorgegeben.

## Nächste empfohlene Aufgabe
- Sicherstellen, dass der erfolgreich erzeugte Socket auch bei fehlgeschlagener Bindung explizit freigegeben wird. Fehlerstatus und bisher funktionierenden Erfolgsfall beibehalten.
- Passung: Übt Ressourcenbesitz bei einer späteren fehlgeschlagenen Operation; knüpft an den bereits verstandenen ungültigen Descriptor nach socket()-Fehler an.
- Noch nicht zu listen() übergehen. Ergebnisprüfung der Adressumwandlung bleibt ebenfalls offen.
- Sitzung pausiert. Beim nächsten Mal zuerst die noch fehlende explizite Socket-Freigabe bei fehlgeschlagenem bind() bearbeiten. Anwendungscode wurde vom Mentor nicht verändert.

## Zusammenarbeit
- Deutsch; eine überschaubare Programmieraufgabe pro Schritt.
- Explizite Nutzerpräferenz: Aufgaben nur mit Ziel, Kontext im HTTP-Server-Aufbau und beobachtbaren Prüfkriterien stellen. Keine Datentypen, konkreten APIs, Umsetzungsschritte oder Lösungshinweise vorgeben. Solche Hilfen nur auf ausdrückliche Nachfrage geben. Die frühere Vorgabe von std::uint16_t und htons()/ntohs() war zu detailliert.
- Keine Änderungen an Anwendungscode ohne ausdrücklichen Auftrag. Lernfortschritt darf gepflegt werden.
- Fortschritt aus dem aktuellen Checkout verwenden; Synchronisierung und Versionsverwaltung bleiben beim Nutzer.
