#include "Track.h"
#include "music.h"

int main() {
    Music_Manager manager;

    manager.Add_Track(185, "Track One", {"Artist A"});
    manager.Add_Track(243, "Track Two", {"Artist B", "Artist C"});
    manager.Add_Track(62, "Track Three", {"Artist D"});
    manager.Add_Track(300, "Track Four", {"Artist E"});

    manager.Play_Track_N(2);

    manager.Add_to_Tail_queue(4);
    Track bonus(95, "Bonus Track", {"Guest"});
    manager.Add_to_Front_queue(bonus);

    manager.Play_Next();
    manager.Play_Next();
    manager.Play_Next();

    manager.Next_on_N(2);
    manager.Behind_on_N(10);

    manager.Swap_tracks(1, 3);
    manager.Play_Track_N(1);

    manager.Delete_from_history(2);

    return 0;
}
