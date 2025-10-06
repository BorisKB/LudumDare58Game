#include "MapGeneration.h"
Mesh CreateGridMesh(float cellSize,int mapSize) 
{
    Mesh mesh = { 0 };

    int vertexCount = mapSize * mapSize * 4;
    int indexCount = mapSize * mapSize * 6;

    mesh.vertices = (float *)RL_CALLOC(vertexCount * 3, sizeof(float));
    mesh.normals = (float *)RL_CALLOC(vertexCount * 3, sizeof(float));
    mesh.texcoords = (float *)RL_CALLOC(vertexCount * 2, sizeof(float));
    mesh.indices = (unsigned short *)RL_CALLOC(indexCount, sizeof(unsigned short));

    mesh.vertexCount = vertexCount;
    mesh.triangleCount = indexCount / 3;

    float offsetX = mapSize * cellSize / 2.0f;
    float offsetZ = mapSize * cellSize / 2.0f;

    int vertIndex = 0;
    int idxIndex = 0;

    for (int y = 0; y < mapSize; y++) 
    {
        for (int x = 0; x < mapSize; x++) 
        {
            float left = x * cellSize - offsetX;
            float right = (x + 1) * cellSize - offsetX;
            float bottom = y * cellSize - offsetZ;
            float top = (y + 1) * cellSize - offsetZ;

            int tile = GetRandomValue(0,3);

            int rngRotate = GetRandomValue(0,1);
            float uvMinX, uvMaxX, uvMinY, uvMaxY;
            if (tile == 0) { uvMinX = 0.0f; uvMaxX = 0.5f; uvMinY = 1.0f; uvMaxY = 0.5f;} // up-left
            else if (tile == 1) { uvMinX = 0.5f; uvMaxX = 1.0f; uvMinY = 1.0f; uvMaxY = 0.5f;} // up-right
            else if (tile == 2) { uvMinX = 0.0f; uvMaxX = 0.5f; uvMinY = 0.5f; uvMaxY = 0.0f;} // down-left
            else { uvMinX = 0.5f; uvMaxX = 1.0f; uvMinY = 0.5f; uvMaxY = 0.0f;} // down-right

            switch (rngRotate) {
                case 0: 
                    break;
                case 1:
                    float value = uvMinX;
                    float value2 = uvMaxX;
                    uvMinX = uvMinY;
                    uvMaxX = uvMaxY;
                    uvMinY = value;
                    uvMaxY = value2;
                    break;
                default:
                    break;
            }

            // bottom-left
            mesh.vertices[vertIndex * 3] = left;      // x  
            mesh.vertices[vertIndex * 3 + 1] = 0.0f;  // y
            mesh.vertices[vertIndex * 3 + 2] = bottom;// z
            mesh.texcoords[vertIndex * 2] = uvMinX;   // u
            mesh.texcoords[vertIndex * 2 + 1] = uvMinY;// v
            mesh.normals[vertIndex * 3] = 0.0f; mesh.normals[vertIndex * 3 + 1] = 1.0f; mesh.normals[vertIndex * 3 + 2] = 0.0f;
            vertIndex++;

            // bottom-right
            mesh.vertices[vertIndex * 3] = right;
            mesh.vertices[vertIndex * 3 + 1] = 0.0f;
            mesh.vertices[vertIndex * 3 + 2] = bottom;
            mesh.texcoords[vertIndex * 2] = uvMaxX;
            mesh.texcoords[vertIndex * 2 + 1] = uvMinY;
            mesh.normals[vertIndex * 3] = 0.0f; mesh.normals[vertIndex * 3 + 1] = 1.0f; mesh.normals[vertIndex * 3 + 2] = 0.0f;
            vertIndex++;

            // top-right
            mesh.vertices[vertIndex * 3] = right;
            mesh.vertices[vertIndex * 3 + 1] = 0.0f;
            mesh.vertices[vertIndex * 3 + 2] = top;
            mesh.texcoords[vertIndex * 2] = uvMaxX;
            mesh.texcoords[vertIndex * 2 + 1] = uvMaxY;
            mesh.normals[vertIndex * 3] = 0.0f; mesh.normals[vertIndex * 3 + 1] = 1.0f; mesh.normals[vertIndex * 3 + 2] = 0.0f;
            vertIndex++;

            //top-left
            mesh.vertices[vertIndex * 3] = left;
            mesh.vertices[vertIndex * 3 + 1] = 0.0f;
            mesh.vertices[vertIndex * 3 + 2] = top;
            mesh.texcoords[vertIndex * 2] = uvMinX;
            mesh.texcoords[vertIndex * 2 + 1] = uvMaxY;
            mesh.normals[vertIndex * 3] = 0.0f; mesh.normals[vertIndex * 3 + 1] = 1.0f; mesh.normals[vertIndex * 3 + 2] = 0.0f;
            vertIndex++;

            int baseIdx = (y * mapSize + x) * 4;
            //(bottom-left), 3 (top-left), 2 (top-right)
            mesh.indices[idxIndex++] = baseIdx + 0;
            mesh.indices[idxIndex++] = baseIdx + 3;
            mesh.indices[idxIndex++] = baseIdx + 2;
            //(bottom-left), 2 (top-right), 1 (bottom-right)
            mesh.indices[idxIndex++] = baseIdx + 0;
            mesh.indices[idxIndex++] = baseIdx + 2;
            mesh.indices[idxIndex++] = baseIdx + 1;
        }
    }

    UploadMesh(&mesh, false);
    return mesh;
}
Mesh GenerateMap(float cellSize, int mapSize)
{
    Mesh mesh = { 0 };

    int vertexCount = (mapSize + 1) * (mapSize + 1);
    int indexCount = mapSize * mapSize * 6;

    mesh.vertices = (float *)RL_CALLOC(vertexCount * 3, sizeof(float));
    mesh.normals = (float *)RL_CALLOC(vertexCount * 3, sizeof(float));
    mesh.texcoords = (float *)RL_CALLOC(vertexCount * 2, sizeof(float));
    mesh.indices = (unsigned short *)RL_CALLOC(indexCount, sizeof(unsigned short));

    mesh.vertexCount = vertexCount;
    mesh.triangleCount = indexCount / 3;

    float offsetX = (float)mapSize * cellSize / 2.0f;
    float offsetZ = (float)mapSize * cellSize / 2.0f;
    for (int y = 0; y <= mapSize; y++) 
    {
        for (int x = 0; x <= mapSize; x++) 
        {
            int index = (y * (mapSize + 1) + x) * 3;
            mesh.vertices[index] = x * cellSize - offsetX;
            mesh.vertices[index + 1] = 0.0f;
            mesh.vertices[index + 2] = y * cellSize - offsetZ;
            //normals
            mesh.normals[index] = 0.0f;
            mesh.normals[index + 1] = 1.0f;
            mesh.normals[index + 2] = 0.0f;

            //uv
            int texIndex = (y * (mapSize + 1) + x) * 2;
            mesh.texcoords[texIndex] = (float)x / mapSize;
            mesh.texcoords[texIndex + 1] = (float)y / mapSize;
        }
    }
    int index = 0;
    for (int y = 0; y < mapSize; y++) 
    {
        for (int x = 0; x < mapSize; x++) 
        {
            int topLeft = y * (mapSize + 1) + x;
            int topRight = topLeft + 1;
            int bottomLeft = (y + 1) * (mapSize + 1) + x;
            int bottomRight = bottomLeft + 1;

            //(topLeft, bottomLeft, bottomRight)
            mesh.indices[index++] = topLeft;
            mesh.indices[index++] = bottomLeft;
            mesh.indices[index++] = bottomRight;

            //(topLeft, bottomRight, topRight)
            mesh.indices[index++] = topLeft;
            mesh.indices[index++] = bottomRight;
            mesh.indices[index++] = topRight;
        }
    }

    UploadMesh(&mesh, false);
    return mesh;
}