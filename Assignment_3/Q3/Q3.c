#include<stdio.h>
#include<stdlib.h>
#include<math.h>


enum{ T_DOT=0, T_LINE, T_TRIANGLE, T_SQUARE, T_RECTANGLE};
enum{PROP_AREA=0, PROP_PERIMETER, PROP_DISTANCE};

typedef struct{int type;    float x,y;}                  Dot;

typedef struct{int type ;   float x1,y1,x2,y2;}          Line;

typedef struct{int type;    float x1,y1,x2,y2,x3,y3 ;}   Triangle;

typedef struct{int type;    float x,y, side;}             Square;

typedef struct{int type;    float x,y,width , height;}       Rectangle;

static float dist(float x1, float y1, float x2, float y2){
    return sqrt((x2-x1)*(x2-x1)+(y2-y1)*(y2-y1));
}

float calculateProperty(void *shapePtr, int propertyType){
    if(shapePtr==NULL || propertyType<PROP_AREA || propertyType>PROP_DISTANCE)
        return -1.0f;

    switch(*(int *)shapePtr){           /*for type tag*/
        case T_DOT:{
            Dot *d = (Dot*)shapePtr;
            if(propertyType==PROP_DISTANCE)return dist(0,0,d->x, d->y);
            return 0.0f;                /*when pointer has no area*/
        }
        case T_LINE:{
            Line *l = (Line*)shapePtr;
            if(propertyType ==PROP_AREA)return 0.0f;
            if(propertyType ==PROP_PERIMETER)return dist(l->x1, l->y1, l->x2, l->y2);
            return dist(0,0,(l->x1 + l->x2)/2, (l->y1 +l->y2)/2);
        }
        case T_TRIANGLE:{
            Triangle *t= (Triangle*)shapePtr;
            if(propertyType == PROP_AREA)
                return fabsf(t->x1 *(t->y2 - t->y3)+ t->x2*(t->y3 - t->y1)
                + t->x3 *(t->y1-t->y2))/2.0f;
            
            if(propertyType == PROP_PERIMETER)
                  return dist(t->x1, t->y1, t->x2, t->y2) + dist(t->x2, t->y2, t->x3, t->y3)
                    +dist(t->x3, t->y3, t->x1,t->y1);
            return dist(0,0,(t->x1+t->x2+ t->x3)/3, (t->y1, t->y2, t->y3)/3);
        }
        case T_SQUARE:{
            Square *s = (Square * )shapePtr;
            if(propertyType ==PROP_AREA) return s->side * s->side;
            if(propertyType == PROP_PERIMETER) return 4*s->side;
            return dist(0,0,s->x + s->side /2, s->y + s->side /2);
        }

        case T_RECTANGLE:{
            Rectangle *r = (Rectangle *)shapePtr;
            if(propertyType == PROP_AREA) return r->width * r->height;
            if(propertyType == PROP_PERIMETER)  return 2*(r->width+ r->height);
            return dist(0,0,r->x + r->width/2, r->y + r->height);
        }
        default:
            return -1.0f;
    }   
}
static const char *shapeName(void *p){
        static const char *names[] ={"Dot","Line","Traingle","Square", "Rectangle"};
        int t = *(int *)p;
        return (t>=0 && t<= 4)? names[t]: "Unknown";
}

int main(void){
    enum {COUNT = 5};
    void *shapes[COUNT];

    Dot *d =malloc(sizeof(Dot));            *d = (Dot){T_DOT, 3,4};
      Line *l =malloc(sizeof(Line));            *l = (Line){T_LINE,0,0,6,8};
        Triangle *t =malloc(sizeof(Triangle));            *t = (Triangle){T_TRIANGLE,0,0, 4,0,0,3};
          Square *s =malloc(sizeof(Square));            *s = (Square){T_SQUARE, 1,1,2};
            Rectangle *r =malloc(sizeof(Rectangle));            *r = (Rectangle){T_RECTANGLE, 2,3,5,4};
    if(!d||!l||!t||!s||!r){
        fprintf(stderr, "Allocation Failed\n");
        free(d);free(l);free(t);free(s);free(r);
        return 1;
    }

    shapes[0] = d; shapes[1] = l; shapes[2]= t; shapes[3]=s; shapes[4]=r;

    printf("%-10s %10s %12s %16s\n", "shapes","AREA", "PERIMETER","DISTfrom ORIGN" );
    for(int i=0; i<COUNT; i++)
        printf("%-10s %10.3f %12.3f %16.3f\n", shapeName(shapes[i]),
    calculateProperty(shapes[i], PROP_AREA),
    calculateProperty(shapes[i], PROP_PERIMETER),
    calculateProperty(shapes[i], PROP_DISTANCE));

    for(int i=0; i<COUNT; i++) free(shapes[i]);
    return 0;

        }