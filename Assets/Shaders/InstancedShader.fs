#version 100

precision mediump float;

// Input vertex attributes (from vertex shader)
varying vec2 fragTexCoord;
varying vec3 fragPosition;
varying vec4 fragColor;


void main()
{
    gl_FragColor = vec4(0.45, 0.45, 0.15, 1.0);
}
