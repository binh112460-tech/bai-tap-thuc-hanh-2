#include <stdio.h>
#include <stdlib.h>
typedef struct {
    char hoten[30];
    int masv;
    float d1, d2, d3;
} Data;
typedef struct tagNode {
    Data infor;
    struct tagNode *link;
} Node;
typedef struct {
    Node *pHead;
    Node *pTail;
    int spt;
} LList;
void initList(LList *L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}
int emptyList(LList L) {
    return (L.spt == 0);
}
void insert_Head(LList *L, Data x) {
    Node *pp = (Node *)malloc(sizeof(Node));
    pp->infor = x;
    pp->link = NULL;
    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } else {
        pp->link = L->pHead;
        L->pHead = pp;
    }
    L->spt++;
}
int insert_Tail(LList *L, Data x) {
    Node *pp =  (Node *)malloc(sizeof(Node));
    pp->infor = x;
    pp->link = NULL;
    if (pp == NULL) return 0;
    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } else {
        L->pTail->link = pp;
        L->pTail = pp;
    }
    L->spt++;
    return 1;
}
Node *findNode(LList L, int masv) {
    Node *pp = L.pHead;
    while (pp != NULL && pp->infor.masv != masv)
        pp = pp->link;
    return pp;
}
int insert_After(LList *L, Node *p, Data x) {
    Node *pp =  (Node *)malloc(sizeof(Node));
    pp->infor = x;
    pp->link = NULL;
    if (pp == NULL) return 0;
    pp->link = p->link;
    p->link = pp;
    if (p == L->pTail)    
        L->pTail = pp;
    L->spt++;
    return 1;
}
void freeList(LList *L) {
    Node *pp = L->pHead;
    while (pp != NULL) {
        Node *next = pp->link;
        free(pp);
        pp = next;
    }
    initList(L);
}
void nhap(Data *x) {
    printf("Nhap ma sv (<=0 de huy): ");
    scanf("%d", &(x->masv));
    if (x->masv > 0) {
        printf("Nhap ho ten: ");
        scanf(" %29[^\n]", x->hoten);
        printf("Nhap diem mon 1: ");
        scanf("%f", &(x->d1));
        printf("Nhap diem mon 2: ");
        scanf("%f", &(x->d2));
        printf("Nhap diem mon 3: ");
        scanf("%f", &(x->d3));
    }
}
void in(Data x) {
    printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n",
           x.hoten, x.masv, x.d1, x.d2, x.d3);
}
void processList(LList L) {
    if (emptyList(L)) {
        printf("Danh sach rong!\n");
        return;
    }
    Node *pp = L.pHead;
    while (pp != NULL) {
        in(pp->infor);
        pp = pp->link;
    }
}
void ghep(LList L1, LList L2, LList *L){
	initList(L);
	Node *p1 = L1.pHead;
	Node *p2 = L2.pHead;
	if(L1.spt < L2.spt){
		while (p1!=NULL){
			insert_Head(L, p1->infor);
			insert_Head(L, p2->infor);
			p1 = p1->link;
			p2=p2->link;
		}
		while(p2!=NULL){
		insert_Head(L, p2->infor);
		p2 = p2->link;
		}
	}
	else{
		while(p2!=NULL){
			insert_Head(L, p2->infor);
			insert_Head(L, p1->infor);
			p2 = p2->link;
			p1 = p1->link;
		}
		while(p1!=NULL){
			insert_Head(L, p1->infor);
			p1 = p1->link;
		}
	}
}
void chentang(LList*L, Data x){
	Node *pp = L->pHead , *q;
	while(pp!=NULL && pp->infor.masv < x.masv){
		q= pp;
		pp=pp->link;
	}
	if(pp==L->pHead) insert_Head(L,x);
	else insert_After(L,q,x);
}
void del_Head(LList *L){
	Node *pp;
	if(emptyList(*L)) return;
	else{
		pp = L->pHead;
		free(pp);
		L->spt--;
		if(L->pHead==NULL) L->pTail=NULL;
	}
}
void sxchon(LList L){
	Node *min;
	Node *i, *j;
	for(i=L.pHead; i->link != NULL ; i = i->link){
		min = i;
		for(j=i->link; j != NULL ; j = j->link){
			if(j->infor.masv<min->infor.masv)
				min = j;
			}
		if(min!=i){
			Data t = min->infor;
			min->infor = i->infor;
			i->infor = t;
		}
	}
}
int main() {
    LList L;
    int kt = 0;
    Data x;
    initList(&L);
    do {
        printf("\nChuong trinh lam viec voi DSLK don SV\n");
        printf("\n1: Them nut vao dau danh sach");
        printf("\n2: Them nut vao cuoi danh sach");
        printf("\n3: Them nut vao sau mot nut khac trong danh sach");
        printf("\n4: ghep nhieu danh sach thanh 1 danh sach");
        printf("\n5: sap xep va in ra danh sach");
        printf("\n9: Duyet ds");
        printf("\n0: Thoat");
        printf("\nMoi ban chon: ");
        int chon;
        scanf("%d", &chon);
        switch (chon) {
            case 1:
                nhap(&x);
                if (x.masv > 0) {
                    insert_Head(&L, x);
                }
                break;

            case 2:
                nhap(&x);
                if (x.masv > 0) {
                    insert_Tail(&L, x);
                }
                break;
            case 3: {
                int ma;
                printf("Nhap ma sv cua nut can chen phia sau: ");
                scanf("%d", &ma);
                Node *p = findNode(L, ma);
                if (p == NULL) {
                    printf("Khong tim thay sv co ma %d!\n", ma);
                } else {
                    printf("Nhap thong tin sv moi:\n");
                    nhap(&x);
                    if (x.masv > 0) {
                        if (!insert_After(&L, p, x))
                            printf("Khong du bo nho!\n");
                    }
                }
                break;
            }
            case 4:
            	
            	
            case 5:
            	sxchon(L);
            	processList(L);
            	break;
            	
            case 9:
                processList(L);
                break;

            case 0:
                printf("Bye bye\n");
                kt = 1;
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (kt == 0);
    freeList(&L);
    return 0;
}
