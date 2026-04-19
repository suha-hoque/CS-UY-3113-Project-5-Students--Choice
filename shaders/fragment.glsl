#version 330

uniform sampler2D texture0;
uniform vec2 lightPosition;
uniform float time;

in vec2 fragTexCoord;
in vec2 fragPosition;

out vec4 finalColor;

void main()
{
    vec4 color = texture(texture0, fragTexCoord);

    float pulse = sin(time * 2.0) * 10.0;

    float innerRadius = 50.0 + pulse;
    float outerRadius = 170.0 + pulse;

    float dist = distance(lightPosition, fragPosition);

    float brightness;

    if (dist <= innerRadius)
    {
        brightness = 1.0;
    }
    else if (dist <= outerRadius)
    {
        float t = (dist - innerRadius) / (outerRadius - innerRadius);

        // smoother fade
        t = t * t * (3.0 - 2.0 * t);

        brightness = 1.0 - t * 0.97;
    }
    else
    {
        brightness = 0.03;
    }

    finalColor = vec4(color.rgb * brightness, color.a);
}