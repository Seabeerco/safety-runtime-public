# ============================================================
# Compiler und Compileroptionen
# ============================================================

# CXX ist eine vordefinierte Make-Variable (Standard: g++).
# CXXFLAGS enthält Compileroptionen (standardmäßig leer).
#
# Beide Variablen können beim Make-Aufruf überschrieben werden:
# make CXXFLAGS="-std=c++20 -Wall -Wextra"
#
# Änderungen an Compileroptionen erkennt Make standardmäßig
# nicht als Grund für eine Neukompilierung.
# Mit "make -B" kann ein vollständiger Build erzwungen werden.

CXX = g++
CXXFLAGS = -std=c++17


# ============================================================
# Build-Regeln
# ============================================================

# Allgemeine Syntax:
#
# Target: Abhängigkeit1 Abhängigkeit2 ...
#     Befehl
#
# Wichtig: Befehle müssen mit einem TAB beginnen.
#
# Make verwendet standardmäßig das erste Target als Startziel.
# In unserem Fall ist das "app".
#
# Make prüft die Abhängigkeiten rekursiv:
# - Fehlt eine benötigte Datei, wird sie zunächst erstellt.
# - Ist eine Abhängigkeit neuer als das Target, wird es neu gebaut.
# - Sind alle Abhängigkeiten aktuell, passiert nichts.
#
# Die Prüfung erfolgt standardmäßig über Dateizeitstempel.
#
# Automatische Variablen:
# $@ = Name des aktuellen Targets
# $< = erste Abhängigkeit
# $^ = alle Abhängigkeiten (ohne Duplikate)


# ------------------------------------------------------------
# 1. Linking
# ------------------------------------------------------------

# Das ausführbare Programm benötigt beide Objektdateien.
#
# Make stellt zunächst sicher, dass app.o und heartbit.o
# existieren und aktuell sind.
#
# Anschließend werden beide Objektdateien zusammen mit den
# benötigten Laufzeitbibliotheken zum Programm "app" gelinkt.
#
# $^ = app.o heartbit.o
# $@ = app

app: app.o heartbit.o
	$(CXX) $^ -o $@


# ------------------------------------------------------------
# 2. Kompilierung von app.cpp
# ------------------------------------------------------------

# app.o hängt von app.cpp und heartbit.h ab.
#
# Ändert sich eine dieser Dateien, wird app.o neu kompiliert.
#
# -c = nur kompilieren, nicht linken
# -o = Name der Ausgabedatei
#
# $< = src/app.cpp
# $@ = app.o
#
# Die Headerdatei ist eine Abhängigkeit, wird aber nicht
# separat kompiliert. Sie wird durch #include eingebunden.

app.o: src/app.cpp src/heartbit.h
	$(CXX) $(CXXFLAGS) -c $< -o $@


# ------------------------------------------------------------
# 3. Kompilierung von heartbit.cpp
# ------------------------------------------------------------

# heartbit.o hängt von heartbit.cpp und heartbit.h ab.
#
# Änderungen an einer dieser Dateien führen zur
# Neukompilierung von heartbit.o.
#
# $< = src/heartbit.cpp
# $@ = heartbit.o

heartbit.o: src/heartbit.cpp src/heartbit.h
	$(CXX) $(CXXFLAGS) -c $< -o $@


# ============================================================
# Aufräumen
# ============================================================

# .PHONY kennzeichnet clean als Ziel, das keine Datei erzeugt.
#
# Dadurch wird clean immer ausgeführt, auch wenn eine Datei
# namens "clean" im Projektverzeichnis existiert.

.PHONY: clean

# make clean entfernt alle erzeugten Build-Dateien.
#
# rm -f:
# - entfernt die angegebenen Dateien
# - meldet keinen Fehler, wenn eine Datei nicht existiert

clean:
	rm -f app.o heartbit.o app