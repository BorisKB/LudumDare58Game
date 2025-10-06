#include "Particle.h"

#define MAX_PARTICLE 1000

Matrix particleTransform[MAX_PARTICLE];
float particleSpeed[MAX_PARTICLE];
float particlePhase[MAX_PARTICLE];

static int base = CELLS_COUNT_SQR * CELL_SIZE / 2.0f +10;
void InitParticle() 
{
    float x;
    float y;
    float z;
    float rotation;
    float scale;
    for (int i = 0; i < MAX_PARTICLE; ++i)
    {
        x = GetRandomValue(-base,base);
        y = GetRandomValue(1,5);
        z = GetRandomValue(-base,base);
        Matrix translation = MatrixTranslate(x, y, z);
        rotation = GetRandomValue(0,360);
        Matrix rotationMatrix = MatrixRotateZ(rotation * DEG2RAD);
        scale = (float)GetRandomValue(10,30) /500.0f;
        Matrix scaleMatrix = MatrixScale(scale, scale, scale);
        particleSpeed[i] = (float)GetRandomValue(10,50)/100.0f;
        particleTransform[i] = MatrixMultiply(MatrixMultiply(scaleMatrix, rotationMatrix), translation);   
    }
}

void UpdateParticle(float delta)
{
    float swayAmplitude = 0.005f;
    float swaySpeed = 0.1f;
    for (int i = 0; i < MAX_PARTICLE; ++i)
    {
        float swayOffsetX = sinf(particlePhase[i]) * swayAmplitude;
        float swayOffsetZ = cosf(particlePhase[i]) * swayAmplitude;

        particlePhase[i] += swaySpeed * delta;

        if(particleTransform[i].m13 < -1)
        {
            particleTransform[i].m13 = GetRandomValue(10,25);
            particlePhase[i] = GetRandomValue(0, 628) / 100.0f;
        }
        particleTransform[i] = MatrixMultiply(particleTransform[i], MatrixTranslate(swayOffsetX,-delta *particleSpeed[i], swayOffsetZ));
    }
}

void DrawParticle()
{
    DrawMeshInstanced(particleModel.meshes[0], particleModel.materials[0], particleTransform, MAX_PARTICLE);
}