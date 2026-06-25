#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<time.h>
struct Song {
    char name[500];
    char artist[300];
    int duration;
    int favorite;
    struct Song* next;
    struct Song* prev;
};

struct Queue{
struct Song *song;
struct Queue*next;
};

struct Stack {
struct Song *song;
struct Stack *next;
};
char playlist_name[50];
struct Song* head=NULL;
struct Song* tail=NULL;
struct Song* current = NULL;
struct Queue *front=NULL;
struct Queue *rear= NULL;
struct Stack *top=NULL;
int loop=0;
int shuffle=0;
void start_playlist() {
    current = head;
}

void add_song() {
struct Song*newnode= malloc (sizeof(struct Song));
printf("Enter song name: ");
scanf(" %[^\n]", newnode->name);
printf("Enter artist name: ");
scanf(" %[^\n]", newnode->artist);
printf("Enter duration of the song: ");
scanf("%d", &newnode->duration);
newnode->next=NULL;
newnode->prev=NULL;
newnode->favorite=0;

if(head==NULL) {
    newnode->prev=NULL;
    head=tail=newnode;
    return;
}
tail->next=newnode;
newnode->prev=tail;
tail=newnode;
}

void display_playlist() {
struct Song*temp=head;
while(temp!=NULL) {
    printf("Song: %s\n", temp->name);
    printf("Artist: %s\n", temp->artist);
    printf("Duration: %d\n", temp->duration);
    temp=temp->next;
}
}

void push(struct Song* song) { 
    struct Stack*newnode=(struct Stack*) malloc(sizeof(struct Stack)); 
    newnode->song=song;
    newnode->next=top; 
    top=newnode; 
}

void Recently_played() {
    struct Stack* temp=top;
    if(top==NULL) {
        printf("No recently played tracks\n");
        return;
    }
    printf("Recently played tracks\n");
    while(temp!=NULL) {
        printf("%s by %s\n",temp->song->name, temp->song->artist);
        temp=temp->next;
    }
}

void loop_a_song() {
loop=1;
printf("Loop enabled\n");
}

void disable_loop_song() {
    loop=0;
    printf("Loop disabled\n");
}

void shuffle_on() {
    shuffle=1;
    printf("Shuffle on\n");
    return;
}

void shuffle_off() {
    shuffle=0;
    printf("Shuffle off\n");
    return;
}

void play_current_song() {
    if(current==NULL) {
        printf("No song selected right now. Please select a song to continue\n");
        return;
    } 
    push(current);
    printf("Now playing: %s\n", current->name);
    printf("By: %s\n", current->artist);
   
}

void play_next_song () {
    if(current==NULL) {
        printf("No song selected right now. Please select a song to continue\n");
    }
    else if (loop==1){
        printf("Now playing: %s by artist %s\n", current->name, current->artist);
        return;
    } else if(shuffle==1) {
        struct Song*temp=head;
        int songcount=0;
        while(temp!=NULL) {
            songcount++;
            temp=temp->next;
        }
        temp=head;
        int randomIndex=rand()%songcount;
        if(songcount==0) {
            printf("Playlist is empty\n");
            return;
        }
        for(int i=0; i<randomIndex; i++) {
            temp=temp->next;
        }
        current=temp;
        push(current);
        printf("Now playing %s by %s\n", current->name, current->artist);
    }
    else if (current->next==NULL) {
        printf("This is the last song of the playlist\n");
        return;
    } else {
        current=current->next;
        push(current);
        printf("Now playing: %s\n",current->name);
        printf(" By: %s\n", current->artist);
    }
}

void play_prev_song() {
    if(current==NULL) {
        printf("No song selected right now. Please select a song to continue\n");
        return;
    } else if(current->prev==NULL) {
        printf("There is no song before the current you are listening to\n");
        return;
    } else {
        current=current->prev;
        push(current);
        printf("Now playing: %s\n",current->name);
        printf(" By: %s\n", current->artist);
    }
}
void count_songs() {
    struct Song *temp=head;
    int count=0;
    while(temp!=NULL)
 {
        count++;
        temp=temp->next;
    }
    printf("Total songs in the playlist: %d\n", count);
}

void duration() {
    struct Song*temp=head;
    int sum=0;
    while(temp!=NULL) {
        sum+=temp->duration;
        temp=temp->next;
    }int min=sum/60;
        int sec=sum%60;
        printf("Total duration of the playlist is %dmin %dsec", min,sec);
}

void search_song () {
    char searchname[50];
    printf("Enter the song you want to serach: ");
    scanf(" %[^\n]",searchname);
    struct Song*temp=head;
    while(temp!=NULL) {
if(strcmp(temp->name, searchname)==0) {
        printf("%s by %s\n", temp->name, temp->artist);
        return;
    }
    temp=temp->next;
}
printf("Song not found\n");
}

void delete_song() {
    struct Song* temp = head;
    char delete_song_name[50];
    printf("Enter song to delete: ");
    scanf(" %[^\n]", delete_song_name);
    if(head == NULL) {
      printf("Playlist is empty. Nothing to delete.\n");
        return;
    }
    while(temp != NULL) {
        if(strcmp(temp->name, delete_song_name) == 0) {
            if(head == tail) {
                head = tail = NULL;
            }
            else if(head == temp) {
               head = head->next;
                head->prev = NULL;
            }
            else if(tail == temp) {
                tail = tail->prev;
                tail->next = NULL;
            }

            else {
                temp->next->prev = temp->prev;
                temp->prev->next = temp->next;
            }
            free(temp);
            printf("Song deleted successfully!\n");
            return;
        }
        temp = temp->next;
    }
    printf("Song not found.\n");
}

void enqueue(struct Song* song) {
    struct Queue* newsong=(struct Queue*) malloc (sizeof(struct Queue)) ;
        newsong->song=song;
        newsong->next=NULL;
        if(front==NULL && rear==NULL) {
            front=rear=newsong;
        } else {
            rear->next=newsong;
            rear=newsong;
        }
}

void dequeue() {
if(front==NULL && rear==NULL) {
    printf("Queue is empty\n");
    return;
} else if(front==rear) {
    struct Queue *temp=front;
    front=rear=NULL;
    free(temp);
    return;
} else {
    struct Queue* temp=front;
    printf("Now playing: %s by %s\n",temp->song->name, temp->song->artist);
    front=front->next;
    free(temp);
}
}
void peek() {
    if(front==NULL) {
        printf("Queue is empty\n");
        return;
    } else {
    printf("%s\n%s\n", front->song->name, front->song->artist);
}
}

void display_queue() {
    struct Queue*temp=front;
    if(front==NULL && rear==NULL) {
        printf("Queue is empty\n");
    }else {
        printf("Upcoming songs:\n ");
    while(temp!=NULL) {
        printf("%s\n", temp->song->name);
        temp=temp->next;
    }
}
}

void count_songs_in_queue() {
    struct Queue *temp=front;
    int count2=0;
    while(temp!=NULL)
 {
        count2++;
        temp=temp->next;
    }
    printf("Total songs in the queue: %d\n", count2);
}

void duration_of_queue() {
    struct Queue*temp=front;
    int sum=0;
    while(temp!=NULL) {
        sum+=temp->song->duration;
        temp=temp->next;
    }
    int minq=sum/60;
        int secq=sum%60;
        printf("Total duration of the playlist is %dmin %dsec", minq,secq);
}

void add_favorites() {
    char searchname2[50];
    printf("Enter the song you want to add in favorites: ");
    scanf(" %[^\n]", searchname2);
    struct Song*temp=head;
    while(temp!=NULL) {
    if(strcmp(temp->name, searchname2)==0) {
        temp->favorite=1;
        printf("Added to favorites\n");
        return;
    }
    temp=temp->next;
}
printf("Song not found\n");
}

void remove_favorites() {
    char searchname3[50];
    printf("Enter the song you wnat to remove form favorites");
    scanf(" %[^\n]", searchname3);
    struct Song*temp=head;
    while(temp!=NULL) {
        if(strcmp(temp->name, searchname3)==0) {
            temp->favorite=0;
            printf("Removed from favorites\n");
            return;
        }
        temp=temp->next;
    }
    printf("Song not found");
}

void display_favorites() {
    struct Song* temp=head;
    int found=0;
    while(temp!=NULL) {
        if(temp->favorite==1) {
            found=1;
            printf("%s\n%s\n", temp->name, temp->artist);
        }
           temp=temp->next;
    }
     if(!found) {
        printf("No favorite songs\n");
        return;
    }
}
int main() {
    srand(time(NULL));
    int choice;
    printf("Enter the name of your playlist: ");
    scanf(" %[^\n]", playlist_name);
    while(1) {
        printf("\n===== %s =====\n", playlist_name);
        printf("\n1. Add Song");
        printf("\n2. Display Playlist");
        printf("\n3. Start Playlist");
        printf("\n4. Play Current Song");
        printf("\n5. Play Next Song");
        printf("\n6. Play Previous Song");
        printf("\n7. Search Song");
        printf("\n8. Delete Song");
        printf("\n9. Count Songs");
        printf("\n10. Playlist Duration");
        printf("\n11. Add Favorite");
        printf("\n12. Remove Favorite");
        printf("\n13. Display Favorites");
        printf("\n14. Display Recently Played");
        printf("\n15. Queue Current Song");
        printf("\n16. Play From Queue");
        printf("\n17. Peek Queue");
        printf("\n18. Display Queue");
        printf("\n19. Count Songs In Queue");
        printf("\n20. Queue Duration");
        printf("\n21. Enable Song Loop");
        printf("\n22. Disable Song Loop");
        printf("\n23. Enable Shuffle");
        printf("\n24. Disable Shuffle");
        printf("\n0. Exit");
        printf("\n\nEnter choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: add_song(); break;
            case 2: display_playlist(); break;
            case 3: start_playlist(); break;
            case 4: play_current_song(); break;
            case 5: play_next_song(); break;
            case 6: play_prev_song(); break;
            case 7: search_song(); break;
            case 8: delete_song(); break;
            case 9: count_songs(); break;
            case 10: duration(); break;
            case 11: add_favorites(); break;
            case 12: remove_favorites(); break;
            case 13: display_favorites(); break;
            case 14: Recently_played(); break;
            case 15:
                if(current != NULL)
                enqueue(current);
                else
                    printf("No current song selected\n");
                break;
            case 16: dequeue(); break;
            case 17: peek(); break;
            case 18: display_queue(); break;
            case 19: count_songs_in_queue(); break;
            case 20: duration_of_queue(); break;
            case 21: loop_a_song(); break;
            case 22: disable_loop_song(); break;
            case 23: shuffle_on(); break;
            case 24: shuffle_off();break;
            case 0:
                printf("Exiting Playlist...\n");
                return 0;
            default:
                printf("Invalid Choice\n");
        }
    }
}