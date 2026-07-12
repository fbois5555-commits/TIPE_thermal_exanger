
import numpy as np
"""
OUVRIR LE FICHIER EN MODE UTILISATION LECTURE
"""

contenu = open("Mesure Fuite 10.txt", "r")

"""
LIRE LE FICHIER
"""

lignes = contenu.readlines()

"""
FERMETURE DU FICHIER
"""
contenu.close()

"""
ORDONNER LES DONNEES RECUPEREES
"""
#SUPPRESSION DES LIGNES INUTILES
del(lignes[0])
"""
IL Y A PEUT ETRE BESOIN DE RAJOUTER UN ESPACE
A LA FIN DE LA LIGNE DE LA DERNIERE MESURE
"""
del(lignes[0])
del(lignes[0])
del(lignes[0])
del(lignes[-1])
del(lignes[-1])
print(lignes[-1])
#CREATION DES CONTENEURS
Liste_Heure = []
Liste_Minute = []
Liste_Seconde = []

Liste_Debit1 = []
Liste_Debit2 = []

Liste_T1 = []
Liste_T2 = []
Liste_T3 = []
Liste_T4 = []

#EXTRACTION DES LISTES UTILES
for line in lignes :
    #separation des valeurs
    str_date = line[11:19]
    str_mesures = line[27:]
    str_mesures = str_mesures.replace("D:"," ")
    str_mesures = str_mesures.replace("   "," ")
    #print(str_date)
    #print(str_mesures[:-2])
    heure, minute, seconde = str_date.split(":")
    T1, T2, T3, T4, debit1, debit2 = str_mesures[:-2].split(" ")
    #print(T1)
    
    #print(T1, T2, T3, T4, debit1, debit2)
    Liste_Heure.append(float(heure))
    Liste_Minute.append(float(minute))
    Liste_Seconde.append(float(seconde))

    Liste_Temperature = (float(T1),float(T2),float(T3),float(T4))
    
    debit1 = float(debit1)/60
    debit2 = float(debit2)/60
    Liste_Debit1.append(float(debit1))
    Liste_Debit2.append(float(debit2))

    Liste_T1.append(float(T1))
    Liste_T2.append(float(T2))
    Liste_T3.append(float(T3))
    Liste_T4.append(float(T4))

Liste_Temps = [i*800*10**(-3) for i in range(len(Liste_Debit1))]
#print(Liste_T1)

#Calcul des grandeur caractéristique
def deltaT(t1,t2):
    delta=[]
    for i in range(len(t1)):
        delta.append(abs(t1[i]-t2[2]))
    return delta

def eff(T_s2,T_e1,T_e2):
    e=[]
    d=(deltaT(T_s2,T_e2))
    m=max(deltaT(T_e1,T_e2))
    #print(m)
    #print(d)
    for i in range (len(T_s2)):
        e.append(d[i]/m)
    return e
         
print (eff(Liste_T1,Liste_T2,Liste_T3))
print(eff(Liste_T4,Liste_T3,Liste_T2))
                    
"""
TRACES DES MESURES
"""
#IMPORTATION DE LA BIBLIOTHEQUE
import matplotlib.pyplot as plt
#Trace des debits en fonction du temps
plt.figure("Debits")
#plt.subplot(2,1,1)
plt.plot(Liste_Temps,Liste_Debit1 , color='red')
plt.xlabel("Temps (en s)")
plt.ylabel("Debit (en kg.s-1)")
#plt.subplot(2,1,2)
plt.plot(Liste_Temps,Liste_Debit2 , color='blue')
plt.xlabel("Temps (en s)")
plt.ylabel("Debit (en kg.s-1)")

#Trace des temperatures en fonction du temps
plt.figure("Temperatures")
plt.subplot(2,1,1)
plt.plot(Liste_Temps, Liste_T1, color ='red')
plt.xlabel("Temps (en s)")
plt.ylabel("Temperature 1 (en °C)")
plt.subplot(2,1,2)
plt.plot(Liste_Temps, Liste_T2, color ='blue')
plt.xlabel("Temps (en s)")
plt.ylabel("Temperature 2 (en °C)")
plt.subplot(2,1,1)
plt.plot(Liste_Temps, Liste_T3, color ='green')
plt.xlabel("Temps (en s)")
plt.ylabel("Temperature 3 (en °C)")
plt.subplot(2,1,2)
plt.plot(Liste_Temps, Liste_T4, color ='black')
plt.xlabel("Temps (en s)")
plt.ylabel("Temperature 4 (en °C)")
plt.show()
plt.plot(Liste_Temps,deltaT(Liste_T3,Liste_T2))
plt.show()
plt.plot(Liste_Temps,eff(Liste_T4,Liste_T3,Liste_T1))
plt.show()

# Methode d'integration des trapeze
def integration_trapeze(x,y) :
    d = np.array(x)
    t = np.array(y)
    #NOMBRE D'INTERVALLES UTILES A L'INTEGRATION
    #(il y a un intervalle de moins que le nombre de points)
    #(possibilité d'écrire nbi = n - 1)
    nbi = d.shape[0] - 1     
    #INITIALISATION DE LA SOMME CUMULEE
    integrale=0
    #BOUCLE DE CALCUL ET DE TRACE
    for i in range(nbi): 
        integrale = integrale + 0.5*(t[i+1]+t[i])*(d[i+1]-d[i])
        """
     #TRACE DU trapèze
        ##abscisses des sommets
        x_rect = [d[i], d[i], d[i+1],d[i+1],d[i]]
        ##ordonnées des sommets
        y_rect= [0 ,t[i], t[i+1] ,0 , 0]
        plt.plot(x_rect, y_rect,"b")
        plt.plot(x,y)
        """
    print(f"{integrale} kg")
    #plt.show()   
    return integrale

print(f"La mesure à duree {Liste_Temps[-1]} secondes soit {Liste_Temps[-1]//60} min et {Liste_Temps[-1]%60} s")
integration_trapeze(Liste_Temps,Liste_Debit1)
print(integration_trapeze(Liste_Temps,Liste_Debit1)+integration_trapeze(Liste_Temps,Liste_Debit2))

