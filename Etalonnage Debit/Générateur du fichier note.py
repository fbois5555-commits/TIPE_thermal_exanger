import serial
import time as t

# Configuration du port série
# Assurez-vous également que le débit en bauds (ici 9600) correspond à celui défini dans le sketch Arduino
ser = serial.Serial('COM3', 115200, timeout=1)

# Petite pause pour permettre à la connexion série de s'initialiser
t.sleep(2)

# Ouverture du fichier en mode ajout ('a') pour sauvegarder les données
date=t.ctime()
print(date)
with open("Mesure Tubuliare silicone 30.txt", "a") as fichier:
    try:
        print("Lecture des données (appuyez sur Ctrl+C pour arrêter)...")
        fichier.write("DEBUT DE LA MESURE \n")
        while True:
            # Lecture d'une ligne complète envoyée par l'Arduino
            ligne = ser.readline().decode("utf-8").strip()
            if ligne:
                print(ligne)               # Affiche la donnée dans le terminal
                fichier.write(f"{t.ctime()}"+ ligne + "\n")  # Écrit la donnée dans le fichier avec un retour à la ligne
    except KeyboardInterrupt:
        # Arrêt du script en cas d'interruption par l'utilisateur
        fichier.write("\n" + "FIN.")
        print("\nFIN.")
    finally:
        # Fermeture du port série
        ser.close()
