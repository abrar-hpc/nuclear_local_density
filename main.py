import numpy as np
import matplotlib.pyplot as plt
import json

results_data = json.load(fp:=open("data/density3d.json"))
fp.close() 
density = results_data['density']
xVals = results_data['xVals']
yVals = results_data['yVals']
zVals = results_data['zVals']

density = np.array(density)
from mpl_toolkits.mplot3d import Axes3D

fig = plt.figure()
ax = fig.add_subplot(111, projection='3d')

# Create a meshgrid for the x, y, z values
X, Y, Z = np.meshgrid(xVals, yVals, zVals)

# Flatten the arrays for plotting
x_flat = X.flatten()
y_flat = Y.flatten()
z_flat = Z.flatten()
density_flat = density.flatten()

# Plot the 3D scatter plot
sc = ax.scatter(x_flat, y_flat, z_flat, c=density_flat, cmap='viridis')

# Add color bar which maps values to colors
plt.colorbar(sc)

ax.set_xlabel('X axis')
ax.set_ylabel('Y axis')
ax.set_zlabel('Z axis')
ax.set_title('3D Density Plot')

plt.show()