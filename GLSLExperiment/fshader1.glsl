#version 150

in vec4 color;
out vec4 fColor;

uniform vec4 ObjectColor;
uniform int UseObjectColor;

void main()
{
    if (UseObjectColor == 1)
    {
        fColor = ObjectColor;
    }
    else
    {
        fColor = color;
    }
}