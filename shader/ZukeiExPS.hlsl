#include "common.hlsl"

Texture2D g_Texture : register(t0);
SamplerState g_SamplerState : register(s0);

#define PI (3.14159265f)

//表示する図形を選ぶ（変更したらビルドし直す）
//0:フラワー 1:桜 2:雪の結晶 3:多角形 4:星形 5:モーフィング1(円→多角形) 6:モーフィング2(星形→円)
#define SHAPE (0)

//回転
float2 rotation(float2 tex, float angle)
{
    float c = cos(angle);
    float s = sin(angle);
    return mul(tex, float2x2(c, -s, s, c));
}

//円
float circle(float2 tex, float rad)
{
    return length(tex) - rad;
}

//フラワー
float flower(float2 tex, float size, float num)
{
    float a = atan2(tex.y, tex.x);
    float d = abs(cos(a * num)) * size;
    float len = length(tex);
    return 1.0f - step(len, d);
}

//桜
float sakura(float2 tex, float size, float num)
{
    float width = 0.3f;
    float kirekomi = 1.1f;
    float a = atan2(tex.y, tex.x);
    float d = min(abs(cos(a * num)) + width, abs(sin(a * num)) + kirekomi) * size;
    float l = length(tex);
    return 1.0f - step(l, d);
}

//雪
float snow(float2 tex, float size, float width, float numA, float numB)
{
    float a = atan2(tex.y, tex.x);
    float d = abs(cos(a * numA) * sin(a * numB)) * size + width;
    float l = length(tex);
    return 1.0f - step(l, d);
}

//多角形
float polygon(float2 tex, int n, float size)//多角形4
{
    float a = atan2(tex.x, tex.y) + PI; //中心からピクセルへの角度を0～2PIにする
    float r = 2.0f * PI / n;//頂点間の角度
    return cos(floor(0.5 + a / r) * r - a) * length(tex) - size; //
}

//星型
float star(float2 tex, int n, float t, float size)//★5
{
    float a = 2.0f * PI / n / 2.0f;
    float c = cos(a);
    float s = sin(a);
    float2 r = mul(tex, float2x2(c, -s, s, c));
    return (polygon(tex, n, size) - polygon(r, n, size) * t) / (1 - t);
}

void main(in PS_IN In, out float4 outDiffuse : SV_TARGET)
{
    float ASPECT = (1280.0f / 720.0f);
    float loop = 1.0f;
    float2 uv = frac(In.TexCoord * loop) * 2.0f - 1.0f;
    uv.x *= ASPECT;

    float color = 1.0f;

#if SHAPE == 0
    {//フラワー
        uv = rotation(uv, Parameter.w);
        color = flower(uv, Parameter.y, Parameter.x);
    }
#elif SHAPE == 1
    {//桜
        uv = rotation(uv, Parameter.w);
        color = sakura(uv, Parameter.y, Parameter.x);
    }
#elif SHAPE == 2
    {//雪
        uv = rotation(uv, Parameter.w);
        float width = 0.12f; //中心部の幅
        float numA = 10.0f; //突起の数A
        float numB = Parameter.x; //突起の数B
        color = snow(uv, Parameter.y, width, numA, numB);
    }
#elif SHAPE == 3
    {//多角形
        //頂点数,サイズ
        color = polygon(uv, Parameter.x, Parameter.y);
    }
#elif SHAPE == 4
    {//星型 頂点数 とんがり具合 サイズ
        color = star(uv, Parameter.x, Parameter.z, Parameter.y); //星形
    }
#elif SHAPE == 5
    {
        float before = circle(uv, Parameter.y); //円
        float after = polygon(uv, Parameter.x, Parameter.y); //多角形
        color = lerp(before, after, (-cos(Parameter.w) * 0.5f + 0.5f)); //モーフィング1
    }
#elif SHAPE == 6
    {
        float before = star(uv, Parameter.x, Parameter.z, Parameter.y); //星形
        float after = circle(uv, Parameter.y); //円
        color = lerp(before, after, (-cos(Parameter.w) * 0.5f + 0.5f)); //モーフィング2
    }
#endif

    //図形の内側(0以下)を白、外側を黒にする
    color = smoothstep(0.0f, 0.005f, color);
    outDiffuse.rgb = 1.0f - color;
    outDiffuse.a = 1.0f;
}
