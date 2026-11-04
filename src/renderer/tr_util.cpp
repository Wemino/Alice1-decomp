#include "tr_local.h"
#include "str.h"

extern "C" {

vec2_t cntSt;
byte   cntColor[4];

void RB_StreamBegin( shader_t *shader, int fogNum ) {
	RB_BeginSurface( shader, fogNum );
}

void RB_StreamEnd( void ) {
	int i;

	if ( tess.numVertexes < 3 ) {
		RB_EndSurface();
		return;
	}

	tess.indexes[0] = 0;
	tess.indexes[1] = 1;
	tess.indexes[2] = 2;

	for ( i = 0; i < tess.numVertexes - 2; i++ ) {
		tess.indexes[i * 3 + 0] = i + ( i & 1 );
		tess.indexes[i * 3 + 1] = i - ( i & 1 ) + 1;
		tess.indexes[i * 3 + 2] = i + 2;
		tess.numIndexes += 3;
	}

	RB_EndSurface();
}

void RB_StreamBeginDrawSurf( void ) {
	backEnd.streamStartVertex = tess.numVertexes;
}

void RB_StreamEndDrawSurf( void ) {
	int numVerts = tess.numVertexes - backEnd.streamStartVertex;
	int numIndexes = tess.numIndexes;
	int i;

	if ( numVerts < 3 ) {
		tess.numVertexes = backEnd.streamStartVertex;
		return;
	}

	for ( i = 0; i < numVerts - 2; i++ ) {
		tess.indexes[numIndexes + i * 3 + 0] = backEnd.streamStartVertex + i + ( i & 1 );
		tess.indexes[numIndexes + i * 3 + 1] = backEnd.streamStartVertex + i - ( i & 1 ) + 1;
		tess.indexes[numIndexes + i * 3 + 2] = backEnd.streamStartVertex + i + 2;

		tess.numIndexes += 3;
	}
}
}

static void addTriangle( void ) {
	tess.texCoords[tess.numVertexes][0][0] = cntSt[0];
	tess.texCoords[tess.numVertexes][0][1] = cntSt[1];
	tess.vertexColors[tess.numVertexes][0] = cntColor[0];
	tess.vertexColors[tess.numVertexes][1] = cntColor[1];
	tess.vertexColors[tess.numVertexes][2] = cntColor[2];
	tess.vertexColors[tess.numVertexes][3] = cntColor[3];
	tess.numVertexes++;
	tess.vertexColorValid = 1;
}

extern "C" {

void RB_Vertex3fv( vec3_t v ) {
	tess.xyz[tess.numVertexes][0] = v[0];
	tess.xyz[tess.numVertexes][1] = v[1];
	tess.xyz[tess.numVertexes][2] = v[2];
	addTriangle();
}

void RB_Vertex3f( float x, float y, float z ) {
	tess.xyz[tess.numVertexes][0] = x;
	tess.xyz[tess.numVertexes][1] = y;
	tess.xyz[tess.numVertexes][2] = z;
	addTriangle();
}

void RB_Vertex2f( float x, float y ) {
	tess.xyz[tess.numVertexes][0] = x;
	tess.xyz[tess.numVertexes][1] = y;
	tess.xyz[tess.numVertexes][2] = 0;
	addTriangle();
}

void RB_Color4f( float r, float g, float b, float a ) {
	float scale;

	scale = tr.identityLightByte;

	cntColor[0] = scale * r;
	cntColor[1] = scale * g;
	cntColor[2] = scale * b;
	cntColor[3] = a * 255.0;
}

void RB_Color3f( float r, float g, float b ) {
	RB_Color4f( r, g, b, 1.0 );
}

void RB_Color3fv( vec3_t col ) {
	RB_Color4f( col[0], col[1], col[2], 1.0 );
}

void RB_Color4bv( byte *colors ) {
	cntColor[0] = colors[0];
	cntColor[1] = colors[1];
	cntColor[2] = colors[2];
	cntColor[3] = colors[3];
}

void RB_Texcoord2f( float s, float t ) {
	cntSt[0] = s;
	cntSt[1] = t;
}

void RB_Texcoord2fv( vec2_t st ) {
	cntSt[0] = st[0];
	cntSt[1] = st[1];
}

int RE_GetShaderWidth( qhandle_t hShader ) {
	shader_t *shader;

	if ( !hShader ) {
		shader = tr.defaultShader;
	} else {
		shader = R_GetShaderByHandle( hShader );
	}

	return shader->stages[0]->bundle[0].image[0]->uploadWidth;
}

int RE_GetShaderHeight( qhandle_t hShader ) {
	shader_t *shader;

	if ( !hShader ) {
		shader = tr.defaultShader;
	} else {
		shader = R_GetShaderByHandle( hShader );
	}

	return shader->stages[0]->bundle[0].image[0]->uploadHeight;
}

//
// LED style digits
//
// ****1***
// *      *		8 == /
// 6     *4
// *    * *
// ****2***
// *  *   *
// 7 *--8 5     9
// **     *    **10
// ****3***  12**
//             11

static int Numbers[12][8] = {
	{ 1, 3, 4, 5, 6, 7, 0, 0 },    // 0
	{ 4, 5, 0, 0, 0, 0, 0, 0 },    // 1
	{ 1, 4, 2, 7, 3, 0, 0, 0 },    // 2
	{ 1, 4, 2, 5, 3, 0, 0, 0 },    // 3
	{ 6, 4, 2, 5, 0, 0, 0, 0 },    // 4
	{ 1, 6, 2, 5, 3, 0, 0, 0 },    // 5
	{ 1, 6, 2, 5, 7, 3, 0, 0 },    // 6
	{ 1, 8, 0, 0, 0, 0, 0, 0 },    // 7
	{ 1, 2, 3, 4, 5, 6, 7, 0 },    // 8
	{ 1, 6, 4, 2, 5, 3, 0, 0 },    // 9
	{ 9, 10, 11, 12, 0, 0, 0, 0 }, // .
	{ 2, 0, 0, 0, 0, 0, 0, 0 },    // -
};

static float Lines[13][4] = {
	{ 0, 0, 0, 0 },   // Unused
	{ -4, 8, 4, 8 },  // 1
	{ -4, 4, 4, 4 },  // 2
	{ -4, 0, 4, 0 },  // 3
	{ 4, 8, 4, 4 },   // 4
	{ 4, 4, 4, 0 },   // 5
	{ -4, 8, -4, 4 }, // 6
	{ -4, 4, -4, 0 }, // 7
	{ 4, 8, -4, 0 },  // 8

	{ -1, 2, 1, 2 },  // 9
	{ 1, 2, 1, 0 },   // 10
	{ -1, 0, 1, 0 },  // 11
	{ -1, 0, -1, 2 }, // 12
};

void R_DrawDebugNumber( const vec3_t org, float number, float scale, float r, float g, float b, int precision ) {
	int    i;
	int    j;
	int    l;
	int    num;
	vec3_t up;
	vec3_t right;
	vec3_t pos1;
	vec3_t pos2;
	vec3_t start;
	str    text;
	char   format[20];

	VectorCopy( tr.viewParms.or.axis[2], up );
	VectorScale( tr.viewParms.or.axis[1], -1, right );
	VectorNormalize( up );
	VectorNormalize( right );
	VectorScale( up, scale, up );
	VectorScale( right, scale, right );

	if ( precision > 0 ) {
		sprintf( format, "%%.%df", precision );
		text = va( format, number );
	} else {
		text = va( "%d", (int)number );
	}

	VectorMA( org, -( text.length() - 1 ) * 5, right, start );

	for ( i = 0; i < text.length(); i++ ) {
		if ( text[i] == '.' ) {
			num = 10;
		} else if ( text[i] == '-' ) {
			num = 11;
		} else {
			num = text[i] - '0';
		}

		for ( j = 0; j < 8; j++ ) {
			l = Numbers[num][j];
			if ( l == 0 ) {
				break;
			}

			VectorMA( start, Lines[l][0], right, pos1 );
			VectorMA( pos1, Lines[l][1], up, pos1 );
			VectorMA( start, Lines[l][2], right, pos2 );
			VectorMA( pos2, Lines[l][3], up, pos2 );
			R_DebugLine( pos1, pos2, r, g, b, 1.0 );
		}

		VectorMA( start, 10, right, start );
	}
}
}
