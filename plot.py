import json
import matplotlib.pyplot as plt
import numpy as np


# Fonction pour charger le JSON depuis un fichier
def load_json(file_path):
    with open(file_path, 'r') as f:
        data = json.load(f)
    return data


# Fonction pour tracer la matrice avec matplotlib
def plot_matrix(json_data):
    # Récupérer la matrice depuis le JSON
    matrix = np.array(json_data['density'])  # Convertir en tableau NumPy pour la compatibilité avec matplotlib

    # Tracer la heatmap avec plt.imshow
    plt.figure(figsize=(8, 6))
    plt.imshow(matrix, cmap="viridis", aspect='auto')  # Utilisation de la carte de couleurs 'viridis'
    plt.colorbar(label='Values')  # Afficher la légende pour les valeurs
    plt.xlabel("Columns")
    plt.ylabel("Rows")
    plt.title("Matrix Visualization from JSON")
    plt.xticks(range(matrix.shape[1]))
    plt.yticks(range(matrix.shape[0]))
    plt.show()


# Chemin vers le fichier JSON
json_file_path = "data/density.json"  # Changez ce chemin avec le bon chemin vers votre JSON

# Charger les données depuis le JSON
json_data = load_json(json_file_path)

# Visualiser la matrice
plot_matrix(json_data)
