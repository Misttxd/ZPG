#version 330 core

in vec3 TexCoord;
out vec4 FragColor;

uniform sampler2D textureUnitID;

void main()
{
    // TexCoord udává směr od středu koule k fragmentu, normalizací získáme vektor délky 1
    vec3 direction = normalize(TexCoord);

    const float pi = 3.1415926535897932384626433289197169;
    // atan(z, x) určí vodorovný úhel směru kolem osy Y
    // Úhel z rozsahu -pi až pi převedeme na vodorovnou souřadnici U v rozsahu 0 až 1
    // Například směr (1, 0, 0) má úhel 0 a U = 0,5, směr (0, 0, 1) má U = 0,75
    float u = atan(direction.z, direction.x) / (2.0 * pi) + 0.5;

    // asin(y) určí svislý úhel jednotkového směru a převede ho na souřadnici V
    // Směr nahoru má y = 1 a V = 1, vodorovný směr má y = 0 a V = 0,5
    // Směr dolů má y = -1 a V = 0
    // clamp omezuje y na rozsah -1 až 1, který asin přijímá, i při zaokrouhlovací chybě
    float v = asin(clamp(direction.y, -1.0, 1.0)) / pi + 0.5;

    FragColor = texture(textureUnitID, vec2(u, v));
}
