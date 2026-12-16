/* The home game's mode menu, the system's task 3: the main menu's ring of modes, OPTION, the
   SECRET FACTOR and its shop, the memory card menu and the records. */
#include "player.h"
#include "shinobi.h"
#include "dm.h"
#ifdef HOST_PORT
#include "../../ports/port/include/mvc_fonts.h"
#include "../../ports/port/include/ratio_game.h"
#include "../../ports/port/include/vs_cards.h"
extern OBJ_FILE *obj_dm0c ;
extern PLAYER_WORK *dm0c_menu_set( Uint8 kind, Uint8 no, Uint8 n ) ;
extern PLAYER_WORK *headline_obj_set( Uint8 kind, Uint8 no ) ;
#endif
#ifdef HOST_PORT
#endif

extern void entry_init( PLAYER_WORK *pl_w ) ;
extern void disp_menu( void ) ;
extern void dm0c_wall_paper( int no ) ;
extern void dm0c_vm_win_set( int st ) ;
extern void dm0c_vm_msg_set( void ) ;
extern void home_menu_set( void ) ;
extern void headline_sub_set( int no ) ;
extern void option_game_set( void ) ;
extern void option_key_set( void ) ;
extern void option_adjust_set( void ) ;
extern void disp_adjust_clear( void ) ;
extern void sys_set_init( int kind ) ;
extern void stereo_set( void ) ;
extern void mono_set( void ) ;
extern void Vib_req( int pl_no, int no ) ;
extern void disp_adjust_set( void ) ;
extern void d_point_get( void ) ;
extern void v_point_get( void ) ;
extern int decide_ck( void ) ;
extern int cancel_ck( void ) ;
extern int decide_cancel_ck( void ) ;

void home_menu_init( void ) ;
int home_menu_2p_ck( void ) ;
void home_menu_select( void ) ;
void home_menu_mode( void ) ;
int home_menu_sw_ck( Uint16 side ) ;
void home_menu_decide( void ) ;
void home_game_start( void ) ;
void option_main( void ) ;
void option_return( void ) ;
void option_exit( OPTION_WORK *ow ) ;
void option_game( OPTION_WORK *ow ) ;
void option_key( OPTION_WORK *ow ) ;
void option_adjust( OPTION_WORK *ow ) ;
void option_end( OPTION_WORK *ow ) ;
void secret_factor( void ) ;
void vm_menu( void ) ;
void mode8_main( void ) ;
void option_key_move( OPTION_WORK *ow, Uint16 side ) ;
int lr_select( Uint16 sw, int no, int max, int mode ) ;
int ud_select_loop( Uint16 sw, int no, int max ) ;

#ifdef HOST_PORT
/****************************************************************/
/*			Ratio setup, a page like GAME OPTION's, from the	*/
/*			menu's own pieces: the wall paper, the header bars,	*/
/*			the mode's bubble, label plates and capsules		*/
/****************************************************************/
enum { RM_MATCH, RM_FIRST, RM_EX, RM_TEAMS, RM_LIST, RM_POINTS, RM_START, RM_EXIT, RM_ROWS } ;
enum { RP_IDLE, RP_OUT, RP_ON, RP_BACK } ;

#define RM_PLATE_X	-7.0f	/* the label plates' middle */
#define RM_DOT( x )	( 320.0f + ( x ) * 24.7f )	/* a place on the page, on the screen */
#define RM_DOTY( y )	( 240.0f - ( y ) * 24.7f )

static const Float ratio_wide[RM_START] = { 0.6f, 0.45f, 0.45f, 0.6f, 1.38f, 0.3f } ;	/* the capsules' middles */
/* the rows' places: VERSUS has the match's two above the teams' three */
static const Float ratio_vs_y[RM_ROWS] = { 3.6f, 2.3f, 1.0f, -0.3f, -1.6f, -2.9f, -4.4f, -5.8f } ;
static const Float ratio_team_y[RM_ROWS] = { 0.0f, 0.0f, 0.0f, 2.8f, 0.8f, -1.2f, -3.4f, -5.2f } ;
static const Float *ratio_row_y = ratio_team_y ;
static int ratio_ex ;		/* VERSUS: cards */
static int ratio_draft ;	/* the page is the cards' : 1 before the first match, 2 a loser's pick */
static int ratio_card ;		/* the cursor on the cards */
static int ratio_hold ;		/* frames left on the table after the last pick */
static unsigned ratio_seed ;
static int ratio_match ;	/* VERSUS: the wins a set needs, 0 for single matches */

static int ratio_step ;
static int ratio_row ;
static int ratio_sides ;	/* who chose the mode */
static int ratio_blink ;
static RatioRules ratio_set ;
static PLAYER_WORK *ratio_wall, *ratio_bar[3], *ratio_glow, *ratio_mark[RM_LIST + 1], *ratio_slash[RM_START][3] ;
static PLAYER_WORK *ratio_pick_mark ;

#endif

static Sint32 stereo_keep ;	/* the sound output as OPTION found it */
static Uint16 menu_trg ;	/* both sides' newly pressed buttons */
static Uint16 menu_now ;	/* and those held */
static Float adjust_x_keep ;	/* the screen position as SCREEN ADJUST found it */
static Float adjust_y_keep ;
static Sint32 screen_keep ;

static VEC3 light_dir = { 0.0f, 1.0f, 1.0f } ;	/* the menu's light */

/****************************************************************/
/*			The mode menu, each frame							*/
/****************************************************************/
void home_menu( void )
{
	static void ( *home_menu_jmp[] )( void ) = {
		home_menu_init, home_menu_select, home_menu_mode
	} ;

	if( soft_reset_ck( 1 ) ) return ;
	menu_trg = sw_work[0].on | sw_work[1].on ;
	menu_now = sw_work[0].now | sw_work[1].now ;
	home_menu_jmp[Sys->r_no_1]() ;
	Work_move( 11 ) ;
	Work_move( 12 ) ;
	SysTransSet( disp_menu ) ;
#ifdef HOST_PORT
	if( ratio_step == RP_IDLE && Sys->r_no_1 == 1 ) SysTransSet( host_set_result_disp ) ;
#endif
}

/****************************************************************/
/*			Its set-up, and its music							*/
/****************************************************************/
void home_menu_init( void )
{
	if( Sys->r_no_2 == 0 ){
		Sys->r_no_2 ++ ;
		Palette_Init() ;
		Texture_Init() ;
		TexLoad( 16 ) ;
		work_init() ;
		scr_work_init() ;
		fade_init() ;
		back_color_set( 0 ) ;
		light_dir_set( &light_dir ) ;
		light_amb_set( 1.0f ) ;
		Sys->cnt_0 = 0 ;
#ifdef HOST_PORT
		ratio_step = RP_IDLE ;
#endif
		home_menu_set() ;
		dm0c_wall_paper( 0 ) ;
		fade_set( 0xff000000, 25, FADE_IN ) ;
	} else if( Sys->ended_mode >= 0 ){
		if( Sys->ended_mode == HOME_ARCADE || Sys->ended_mode == HOME_VERSUS || Sys->ended_mode == HOME_TRAINING
		 || Sys->ended_mode == HOME_SCORE || Sys->ended_mode == HOME_NETWORK ){
			stream_req( 28 ) ;
			s3l_fade_in_set( 1 ) ;
			stream_start() ;
		}
		Sys->r_no_1 ++ ;
		Sys->r_no_2 = 0 ;
	} else {
		Sys->r_no_1 ++ ;
		Sys->r_no_2 = 0 ;
		stream_req( 28 ) ;
		s3l_fade_in_set( 1 ) ;
		stream_start() ;
	}
}

/****************************************************************/
/*			1 if a side has no pad: VERSUS can't be chosen		*/
/****************************************************************/
int home_menu_2p_ck( void )
{
	if( !( port_peri[0]->info->type & PDD_DEVTYPE_CONTROLLER ) || !( port_peri[1]->info->type & PDD_DEVTYPE_CONTROLLER ) ) return 1 ;
	return 0 ;
}

#ifdef HOST_PORT
/* a row the page's mode or choices leave out */
static int ratio_skip( int row )
{
	if( row == RM_MATCH ) return Sys->home_mode != HOME_VERSUS ;
	if( row == RM_EX ) return Sys->home_mode != HOME_VERSUS ;
	if( row == RM_FIRST ) return Sys->home_mode != HOME_VERSUS || !ratio_match ;
	return ( row == RM_LIST || row == RM_POINTS ) && !ratio_set.on ;
}

static void ratio_piece_move( PLAYER_WORK *w )
{
}

static PLAYER_WORK *ratio_piece( int obj, Float x, Float y, Float z, Float sx )
{
	PLAYER_WORK *w ;

	if( ( w = work_get( 0, CHAIN_PIT, LIST_TOP ) ) ){
		w->jmp_addr = ratio_piece_move ;
		w->obj = obj_dm0c->obj[obj] ;
		w->pos.x = x ;
		w->pos.y = y ;
		w->pos.z = z ;
		w->scale.x = sx ;
		w->scale.y = w->scale.z = 1.0f ;
		w->fade.r = w->fade.g = w->fade.b = w->fade.trnsl = 1.0f ;
		w->obj_flag = OBJ_POS | OBJ_SCALE | OBJ_TRNSL | OBJ_FADE ;
		w->disp_flag = 1 ;
	}
	return w ;
}

/* a capsule whose left end is at x */
static void ratio_capsule( Float x, Float y, Float wide )
{
	ratio_piece( 95, x, y, -13.0f, 1.0f ) ;
	ratio_piece( 96, x + 5.0f * wide, y, -13.0f, wide ) ;
	ratio_piece( 97, x + 10.0f * wide, y, -13.0f, 1.0f ) ;
}

static Float ratio_capsule_x( int row )
{
	return RM_PLATE_X + 4.1f + 5.0f * ratio_wide[row] ;
}

static void ratio_text( const char *str, Float x, Float y, Float height, Uint32 argb )
{
	host_style_text( MVC_FONT_MENU, x - host_style_width( MVC_FONT_MENU, str, height ) * 0.5f,
		y - height * 0.5f, 0.2f, str, height, argb ) ;
}

/* a row's choices side by side in its capsule, the chosen one lit and marked */
static void ratio_choices( int row, const char **word, int n, int sel )
{
	Float height = row == RM_LIST ? 12.0f : 13.0f, slash = row == RM_LIST ? 13.0f : 16.0f, gap = 0.0f, x, wide[4] ;
	int i ;

	for( i = 0 ; i < n ; i ++ ){
		wide[i] = host_style_width( MVC_FONT_MENU, word[i], height ) ;
		gap += wide[i] + ( i ? slash : 0.0f ) ;
	}
	x = RM_DOT( ratio_capsule_x( row ) ) - gap * 0.5f ;
	for( i = 0 ; i < n ; i ++ ){
		if( i ){
			/* the menu's own stroke piece between them */
			if( i <= 3 && ratio_slash[row][i - 1] ) ratio_slash[row][i - 1]->pos.x = ( x + slash * 0.5f - 320.0f ) / 24.7f ;
			x += slash ;
		}
		ratio_text( word[i], x + wide[i] * 0.5f, RM_DOTY( ratio_row_y[row] ), height,
			i == sel ? 0xff40f0ff : ratio_row == row ? 0xffe0e0e0 : 0xff606068 ) ;
		if( i == sel && row <= RM_LIST && ratio_mark[row] ){
			ratio_mark[row]->pos.x = ( x + wide[i] * 0.5f - 320.0f ) / 24.7f ;
			ratio_mark[row]->scale.x = ( wide[i] + 14.0f ) / 74.0f ;
		}
		x += wide[i] ;
	}
}

static void ratio_menu_disp( void )
{
	static const char *match[2] = { "SINGLE", "SET" } ;
	static const char *ex[2] = { "OFF", "ON" } ;
	static const char *first[3] = { "3", "5", "10" } ;
	static const char *teams[2] = { "NORMAL", "RATIO" } ;
	static const char *list[RATIO_LIST_COUNT] = { "WONG", "COLLECTION", "REBALANCE", "SHAOWEBB" } ;
	static const char *label[RM_START] = { "MATCH", "FIRST TO", "EX CARDS", "TEAMS", "LIST", "POINTS" } ;
	static const Uint32 colour[RM_START] = { 0xff60ff90, 0xffffc040, 0xffff8040, 0xff40e8ff, 0xffd070ff, 0xffff60d0 } ;
	int vs = Sys->home_mode == HOME_VERSUS ;
	char value[16] ;
	const char *one[1] ;
	int i ;

	for( i = vs ? 0 : RM_TEAMS ; i < RM_START ; i ++ ){
		/* single matches have no length, normal teams no list or points */
		ratio_text( label[i], RM_DOT( RM_PLATE_X ), RM_DOTY( ratio_row_y[i] ), 15.0f,
			ratio_skip( i ) ? 0xff707078 : colour[i] ) ;
	}
	if( vs ){
		ratio_choices( RM_MATCH, match, 2, ratio_match != 0 ) ;
		ratio_choices( RM_EX, ex, 2, ratio_ex ) ;
		ratio_choices( RM_FIRST, first, 3, !ratio_match ? -1 : ratio_match == 3 ? 0 : ratio_match == 5 ? 1 : 2 ) ;
	}
	ratio_choices( RM_TEAMS, teams, 2, ratio_set.on ) ;
	ratio_choices( RM_LIST, list, RATIO_LIST_COUNT, ratio_set.on ? ratio_set.list : -1 ) ;
	sprintf( value, "%d", ratio_set.budget ) ;
	one[0] = value ;
	ratio_choices( RM_POINTS, one, 1, ratio_set.on ? 0 : -1 ) ;
	ratio_text( "START", RM_DOT( 0.0f ), RM_DOTY( ratio_row_y[RM_START] ), 17.0f,
		ratio_row == RM_START ? 0xff60ff60 : 0xff309030 ) ;
	ratio_text( "EXIT", RM_DOT( 0.0f ), RM_DOTY( ratio_row_y[RM_EXIT] ), 17.0f,
		ratio_row == RM_EXIT ? 0xffff4040 : 0xff902828 ) ;
}

/* a card's place: the draft's table in two columns, the loser's three in one */
static void card_place( int i, Float *x, Float *y )
{
	if( vc_count() <= VC_OFFER ){
		*x = 0.0f ;
		*y = 1.4f - i * 2.2f ;
	} else {
		*x = ( i & 1 ) ? 6.0f : -6.0f ;
		*y = 1.8f - ( i >> 1 ) * 2.1f ;
	}
}

#define CARD_WIDE	0.9f

static void draft_disp( void )
{
	char value[16], line[48] ;
	const char *title ;
	int side = vc_turn(), i ;
	Float x, y ;

	if( side >= 0 ) sprintf( line, ratio_draft == 2 ? "PLAYER %d TAKES A PERK" : "PLAYER %d PICKS", side + 1 ) ;
	else strcpy( line, "READY" ) ;
	ratio_text( line, RM_DOT( 0.0f ), RM_DOTY( 4.0f ), 20.0f, side == 1 ? 0xff60c0ff : side == 0 ? 0xffff7060 : 0xff60ff60 ) ;
	for( i = 0 ; i < vc_count() ; i ++ ){
		const VcCard *c = vc_card( i ) ;

		vc_face( i, &title, value, sizeof value ) ;
		card_place( i, &x, &y ) ;
		if( c->taken ) sprintf( line, "%dP  %s %s", c->taken, title, value ) ;
		else sprintf( line, "%s  %s", title, value ) ;
		ratio_text( line, RM_DOT( x ), RM_DOTY( y ), 14.0f,
			c->taken ? ( c->taken == 1 ? 0xff904038 : 0xff386890 ) : side >= 0 && i == ratio_card ? 0xff40f0ff : 0xffe0e0e0 ) ;
	}
}

static void draft_page_set( void )
{
	int i ;
	Float x, y ;

	for( i = 0 ; i < vc_count() ; i ++ ){
		card_place( i, &x, &y ) ;
		ratio_capsule( x - 5.0f * CARD_WIDE, y, CARD_WIDE ) ;
	}
	ratio_pick_mark = ratio_piece( 117, 0.0f, 0.0f, -12.99f, 3.0f ) ;
}

/* the cursor's mark, and the side to pick choosing */
static void draft_menu( void )
{
	int side = vc_turn(), i, n = vc_count() ;
	Uint16 sw, lever ;
	Float x, y ;

	SysTransSet( draft_disp ) ;
	card_place( ratio_card, &x, &y ) ;
	if( ratio_pick_mark ){
		ratio_pick_mark->disp_flag = side >= 0 ;
		ratio_pick_mark->pos.x = x ;
		ratio_pick_mark->pos.y = y ;
	}
	if( fade_cnt() ) return ;
	if( side < 0 ){
		if( ratio_hold > 0 ){
			ratio_hold -- ;
			return ;
		}
		ratio_step = RP_IDLE ;
		sw_work[0].on = sw_work[1].on = KEY_START ;
		home_menu_decide() ;
		return ;
	}
	if( vc_card( ratio_card )->taken ){
		for( i = 0 ; i < n && vc_card( i )->taken ; i ++ ) ;
		ratio_card = i < n ? i : 0 ;
		return ;
	}
	sw = menu_sw_get( 1 << side ) ;
	lever = sw & KEY_LEVER ;
	if( lever == KEY_UP || lever == KEY_DOWN || lever == KEY_LEFT || lever == KEY_RIGHT ){
		/* to the next card still on the table: up and down along a column, left and right across */
		int step = n <= VC_OFFER ? 1 : lever == KEY_UP || lever == KEY_DOWN ? 2 : 1 ;

		if( lever == KEY_UP || lever == KEY_LEFT ) step = n - step ;
		i = ratio_card ;
		do {
			i = ( i + step ) % n ;
		} while( i != ratio_card && vc_card( i )->taken ) ;
		if( i == ratio_card ){
			/* the column is used up: any other card */
			do {
				i = ( i + 1 ) % n ;
			} while( i != ratio_card && vc_card( i )->taken ) ;
		}
		ratio_card = i ;
		na_req( 4 ) ;
	} else if( ( sw_work[side].on & ( KEY_START | KEY_LP ) ) || home_menu_sw_ck( side ) ){
		if( vc_take( ratio_card ) ){
			na_req( 2 ) ;
			ratio_hold = 90 ;
		}
	} else if( ratio_draft == 1 && ( sw_work[side].on & KEY_HK ) ){
		vc_reset() ;
		ratio_step = RP_BACK ;
		na_req( 3 ) ;
		fade_set( 0xff000000, 10, FADE_OUT ) ;
	}
}

/* the page built over the cleared ring */
static void ratio_page_set( void )
{
	static const VEC3 tint[8] = {	/* by the mode, as its bubble's words */
		{ 0.25f, 0.8f, 0.3f }, { 0.1f, 0.65f, 0.75f }, { 0.2f, 0.35f, 1.0f }, { 1.0f, 1.0f, 1.0f },
		{ 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f }, { 1.0f, 0.55f, 0.05f }
	} ;
	static const Uint8 bar_part[3] = { 2, 3, 6 } ;
	PLAYER_WORK *w ;
	int i ;

	Work_chain_init( CHAIN_PIT ) ;
	Work_chain_init( CHAIN_FRONT ) ;
	ratio_wall = dm0c_menu_set( 5, 0, 1 ) ;
	/* GAME OPTION's header without its title */
	for( i = 0 ; i < 7 ; i ++ ){
		if( i == 4 ) continue ;
		if( !( w = headline_obj_set( 0, i ) ) ) continue ;
		w->sub_type = 0 ;
		if( i == bar_part[0] ) ratio_bar[0] = w ;
		if( i == bar_part[1] ) ratio_bar[1] = w ;
		if( i == bar_part[2] ) ratio_bar[2] = w ;
	}
	ratio_piece( Sys->home_mode + 8, -9.1f, 6.4f, -12.9f, 1.0f ) ;
	ratio_glow = NULL ;
	memset( ratio_mark, 0, sizeof( ratio_mark ) ) ;
	if( ratio_draft ) draft_page_set() ;
	else {
		ratio_row_y = Sys->home_mode == HOME_VERSUS ? ratio_vs_y : ratio_team_y ;
		memset( ratio_mark, 0, sizeof( ratio_mark ) ) ;
		memset( ratio_slash, 0, sizeof( ratio_slash ) ) ;
		for( i = Sys->home_mode == HOME_VERSUS ? 0 : RM_TEAMS ; i < RM_START ; i ++ ){
			static const Uint8 strokes[RM_START] = { 1, 2, 1, 1, 3, 0 } ;
			int k ;

			ratio_piece( 86, RM_PLATE_X, ratio_row_y[i], -13.0f, 1.0f ) ;
			ratio_capsule( RM_PLATE_X + 4.1f, ratio_row_y[i], ratio_wide[i] ) ;
			if( i <= RM_LIST ) ratio_mark[i] = ratio_piece( 117, 0.0f, ratio_row_y[i], -12.99f, 1.0f ) ;
			for( k = 0 ; k < strokes[i] ; k ++ ) ratio_slash[i][k] = ratio_piece( 108, 0.0f, ratio_row_y[i], -12.98f, 1.0f ) ;
		}
		for( i = RM_START ; i <= RM_EXIT ; i ++ ) ratio_capsule( -2.0f, ratio_row_y[i], 0.4f ) ;
		ratio_glow = ratio_piece( 87, RM_PLATE_X, ratio_row_y[ratio_row], -12.98f, 1.0f ) ;
	}
	ratio_blink = 0 ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( ratio_bar[i] ){
			ratio_bar[i]->work2 = ( Sint32 )&tint[Sys->home_mode] ;
		}
	}
	if( ratio_wall ) ratio_wall->work2 = ( Sint32 )&tint[Sys->home_mode] ;
}

/* what moves: the header's colour, the cursor's glow, the marks */
static void ratio_page_move( void )
{
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		PLAYER_WORK *w = ratio_bar[i] ;

		if( w && w->routine_0 && w->work2 ){
			const VEC3 *c = ( const VEC3 * )w->work2 ;

			w->fade.r = c->x ; w->fade.g = c->y ; w->fade.b = c->z ;
		}
	}
	ratio_blink = ( ratio_blink + 9 ) % 360 ;
	if( ratio_glow ){
		ratio_glow->pos.x = ratio_row < RM_START ? RM_PLATE_X : 0.0f ;
		ratio_glow->pos.y = ratio_row_y[ratio_row] ;
		ratio_glow->fade.trnsl = nlCos( DEG_ANG( ratio_blink ) ) * 0.5f + 0.5f ;
	}
	for( i = 0 ; i <= RM_LIST ; i ++ ){
		if( ratio_mark[i] ) ratio_mark[i]->disp_flag = !ratio_skip( i ) ;
	}
}

/* a mode with teams to choose is decided: its page first */
static int ratio_menu_opens( void )
{
	int sides = 0 ;

	if( Sys->home_mode != HOME_ARCADE && Sys->home_mode != HOME_VERSUS && Sys->home_mode != HOME_TRAINING
	 && Sys->home_mode != HOME_SCORE ) return 0 ;
	if( ( sw_work[0].on & KEY_START ) || home_menu_sw_ck( 0 ) ) sides = 1 ;
	if( ( sw_work[1].on & KEY_START ) || home_menu_sw_ck( 1 ) ) sides |= 2 ;
	if( !sides ) return 0 ;
	ratio_sides = sides ;
	ratio_set = host_ratio_rules( Sys->home_mode ) ;
	ratio_match = host_set_to() ;
	ratio_ex = host_ex() ;
	ratio_draft = 0 ;
	ratio_row = RM_START ;
	ratio_step = RP_OUT ;
	na_req( 2 ) ;
	fade_set( 0xff000000, 10, FADE_OUT ) ;
	return 1 ;
}

static void ratio_menu( void )
{
	Uint16 sw = menu_sw_get( 3 ) ;
	Uint16 lever = sw & KEY_LEVER ;
	int step = lever == KEY_LEFT ? -1 : lever == KEY_RIGHT ? 1 : 0 ;
	int decide = ( menu_trg & KEY_START ) || home_menu_sw_ck( 0 ) || home_menu_sw_ck( 1 ) ;

	if( ratio_step == RP_OUT ){
		if( fade_cnt() ) return ;
		ratio_page_set() ;
		ratio_step = RP_ON ;
		fade_set( 0xff000000, 10, FADE_IN ) ;
		return ;
	}
	if( ratio_step == RP_BACK ){
		if( fade_cnt() ) return ;
		Work_chain_init( CHAIN_PIT ) ;
		Work_chain_init( CHAIN_FRONT ) ;
		home_menu_set() ;
		dm0c_wall_paper( 0 ) ;
		ratio_step = RP_IDLE ;
		fade_set( 0xff000000, 10, FADE_IN ) ;
		return ;
	}
	ratio_page_move() ;
	if( ratio_draft ){
		draft_menu() ;
		return ;
	}
	SysTransSet( ratio_menu_disp ) ;
	if( fade_cnt() ) return ;
	if( lever == KEY_UP || lever == KEY_DOWN ){
		do {
			ratio_row = ud_select_loop( sw, ratio_row, RM_ROWS - 1 ) ;
		} while( ratio_skip( ratio_row ) ) ;
	} else if( step && ratio_row < RM_START ){
		if( ratio_row == RM_MATCH ) ratio_match = ratio_match ? 0 : 3 ;
		else if( ratio_row == RM_EX ) ratio_ex ^= 1 ;
		else if( ratio_row == RM_FIRST ){
			static const int length[3] = { 3, 5, 10 } ;
			int at = ratio_match == 5 ? 1 : ratio_match == 10 ? 2 : 0 ;

			ratio_match = length[( at + step + 3 ) % 3] ;
		} else if( ratio_row == RM_TEAMS ) ratio_set.on ^= 1 ;
		else if( ratio_row == RM_LIST ) ratio_set.list = ( ratio_set.list + step + RATIO_LIST_COUNT ) % RATIO_LIST_COUNT ;
		else {
			ratio_set.budget += step ;
			if( ratio_set.budget < 3 ) ratio_set.budget = 3 ;
			if( ratio_set.budget > 15 ) ratio_set.budget = 15 ;
		}
		na_req( 4 ) ;
	} else if( ( decide && ratio_row == RM_EXIT ) || ( menu_trg & KEY_HK ) ){
		ratio_step = RP_BACK ;
		na_req( 3 ) ;
		fade_set( 0xff000000, 10, FADE_OUT ) ;
	} else if( decide ){
		host_ratio_set( Sys->home_mode, &ratio_set ) ;
		vc_reset() ;
		if( Sys->home_mode == HOME_VERSUS ){
			host_set_start( ratio_match ) ;
			host_ex_set( ratio_ex ) ;
			if( ratio_ex ){
				/* the snake draft first */
				vc_draft( ratio_seed ) ;
				ratio_draft = 1 ;
				ratio_card = 0 ;
				ratio_step = RP_OUT ;
				na_req( 2 ) ;
				fade_set( 0xff000000, 10, FADE_OUT ) ;
				return ;
			}
		}
		ratio_step = RP_IDLE ;
		/* the mode is decided as by those who chose it; the page stays while the screen fades */
		sw_work[0].on = ( ratio_sides & 1 ) ? KEY_START : 0 ;
		sw_work[1].on = ( ratio_sides & 2 ) ? KEY_START : 0 ;
		home_menu_decide() ;
	}
}
#endif

/****************************************************************/
/*			The cursor on the ring of modes						*/
/****************************************************************/
void home_menu_select( void )
{
	static Sint8 ud_tbl[10] = { 4, 2, 1, 0, 0, 8, 7, 6, 6, 6 } ;

	if( !Sys->r_no_2 ){
		if( fade_cnt() ) return ;
		Sys->r_no_2 ++ ;
		Sys->cnt_1 = 8 ;
		Sys->cnt_0 = Sys->home_mode ;
	} else if( Sys->r_no_2 == 1 ){
#ifdef HOST_PORT
		ratio_seed += 1 + ( ( sw_work[0].now | sw_work[1].now ) != 0 ) * 7919 ;
		if( ratio_step == RP_IDLE && host_set_running() && vc_turn() >= 0 ){
			Sys->home_mode = HOME_VERSUS ;
			ratio_draft = 2 ;
			ratio_card = 0 ;
			ratio_set = host_ratio_rules( HOME_VERSUS ) ;
			ratio_step = RP_OUT ;
			fade_set( 0xff000000, 10, FADE_OUT ) ;
		}
		if( ratio_step != RP_IDLE ){
			ratio_menu() ;
			return ;
		}
#endif
		if( !Sys->cnt_1 ){
			if( menu_trg & KEY_LEFT ){
				if( Sys->cnt_0 >= 5 ){
					Sys->cnt_0 ++ ;
					if( Sys->cnt_0 > 8 ) Sys->cnt_0 = 5 ;
					if( Sys->cnt_0 == 5 ) Sys->cnt_0 = 6 ;
				} else {
					Sys->cnt_0 -- ;
					if( Sys->cnt_0 == 1 && home_menu_2p_ck() ) Sys->cnt_0 = 0 ;
					if( Sys->cnt_0 < 0 ) Sys->cnt_0 = 4 ;
				}
				na_req( 1 ) ;
				Sys->cnt_1 = 4 ;
			}
			if( menu_trg & KEY_RIGHT ){
				if( Sys->cnt_0 >= 5 ){
					Sys->cnt_0 -- ;
					if( Sys->cnt_0 < 5 ) Sys->cnt_0 = 8 ;
					if( Sys->cnt_0 == 5 ) Sys->cnt_0 = 8 ;
				} else {
					Sys->cnt_0 ++ ;
					if( Sys->cnt_0 == 1 && home_menu_2p_ck() ) Sys->cnt_0 = 2 ;
					if( Sys->cnt_0 >= 5 ) Sys->cnt_0 = 0 ;
				}
				na_req( 1 ) ;
				Sys->cnt_1 = 4 ;
			}
			if( ( menu_trg & KEY_UP ) || ( menu_trg & KEY_DOWN ) ){
				if( Sys->cnt_0 >= 5 ){
					Sys->cnt_0 = ud_tbl[Sys->cnt_0 - 5] ;
					if( Sys->cnt_0 == 1 && home_menu_2p_ck() ) Sys->cnt_0 = 0 ;
				} else {
					Sys->cnt_0 = ud_tbl[Sys->cnt_0 + 5] ;
				}
				na_req( 1 ) ;
				Sys->cnt_1 = 4 ;
			}
			if( Sys->cnt_0 == 1 && home_menu_2p_ck() ) Sys->cnt_0 = 0 ;
			Sys->home_mode = Sys->cnt_0 ;
#ifdef HOST_PORT
			if( ratio_menu_opens() ) return ;
#endif
			home_menu_decide() ;
		} else {
			if( -- Sys->cnt_1 < 0 ) Sys->cnt_1 = 0 ;
		}
	} else {
		if( fade_cnt() ) return ;
		Sys->game_status = 64 ;
		Sys->r_no_0 = 1 ;
		Sys->r_no_1 = 7 ;
		Sys->r_no_2 = Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7
			= Sys->cnt_0 = Sys->cnt_1 = Sys->cnt_2 = Sys->cnt_3 = 0 ;
		Sys->home_mode = HOME_ARCADE ;
		Sys->ended_mode = 0 ;
	}
}

/****************************************************************/
/*			The mode chosen, each frame							*/
/****************************************************************/
void home_menu_mode( void )
{
	static void ( *home_mode_jmp[] )( void ) = {
		home_game_start, home_game_start, home_game_start, option_main, vm_menu,
		home_game_start, secret_factor, home_game_start, mode8_main
	} ;

	if( Sys->home_mode != HOME_NETWORK && fade_cnt() ) return ;
	home_mode_jmp[Sys->home_mode]() ;
}

/****************************************************************/
/*			A side's decide button								*/
/****************************************************************/
int home_menu_sw_ck( Uint16 side )
{
	Uint16 sw ;

	if( port_peri[side]->support & ( PDD_DGT_TC | PDD_DGT_TZ ) ) sw = KEY_LK | KEY_A2 ;
	else sw = KEY_LK ;
	if( sw_work[side].on & sw ) return 1 ;
	return 0 ;
}

/****************************************************************/
/*			A mode is decided: the sides that play, and the		*/
/*			mode's rules										*/
/****************************************************************/
void home_menu_decide( void )
{
	PLAYER_WORK *pl_w ;
	Sint8 side = 0 ;
	Sint8 i ;

	if( ( sw_work[0].on & KEY_START ) || home_menu_sw_ck( 0 ) ) side = 1 ;
	if( ( sw_work[1].on & KEY_START ) || home_menu_sw_ck( 1 ) ) side += 2 ;
	if( side != 0 ){
		Sys->r_no_1 ++ ;
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		Sys->cnt_0 = 0 ;
		Sys->cnt_1 = 0 ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_3 = 0 ;
		Sys->entry_side = 0 ;
		sys_set_load() ;
		training_init() ;
		switch( Sys->home_mode ){
		case HOME_ARCADE :
			sys_set_load() ;
			break ;
		case HOME_VERSUS :
			Sys->event_flag = 1 ;
			Sys->damage_level = 1 ;
			break ;
		case HOME_TRAINING :
			Sys->no_challenge_flag = -1 ;
			Sys->round_time_no = 3 ;
			Sys->speed_fix = 1 ;
			training_work.side = 0 ;
			mode_cnt_up() ;
			break ;
		case HOME_OPTION :
			break ;
		case HOME_CARD :
			break ;
		case HOME_NETWORK :
			Sys->home_mode = HOME_ARCADE ;
			sys_set_load() ;
			break ;
		case HOME_SECRET :
			break ;
		case HOME_SCORE :
			Sys->cont_enable = 0 ;
			Sys->no_challenge_flag = -1 ;
			Sys->renda_level = 1 ;
			Sys->round_time_no = 2 ;
			Sys->damage_level = 1 ;
			Sys->speed_fix = 1 ;
			mode_cnt_up() ;
			break ;
		case HOME_RECORDS :
			break ;
		}
		Sys->ended_mode = Sys->home_mode ;
		if( Sys->no_challenge_flag ){
			if( ( sw_work[0].on & KEY_START ) || home_menu_sw_ck( 0 ) ) side = 1 ;
			if( ( sw_work[1].on & KEY_START ) || home_menu_sw_ck( 1 ) ) side = 2 ;
		}
		if( Sys->event_flag ) side = 3 ;
		Sys->entry_side = side ;
		Sys->new_side = side ;
		Sys->game_status = 96 ;
		for( i = 0 ; i < 6 ; i ++ ){
			pl_w = &pl_work[i] ;
			memset( pl_w, 0, sizeof( PLAYER_WORK ) ) ;
			pl_w->pl_index = i ;
			entry_init( pl_w ) ;
		}
		if( Sys->entry_side & 1 ) pl_work[0].entry_routine_1 = ENTRY_PLAY ;
		if( Sys->entry_side & 2 ) pl_work[1].entry_routine_1 = ENTRY_PLAY ;
		pl_work[0].side_bit = 1 ;
		pl_work[1].side_bit = 2 ;
		na_req( 2 ) ;
		fade_set( 0xff000000, 10, FADE_OUT ) ;
	} else if( ( sw_work[0].on & KEY_HK ) || ( sw_work[1].on & KEY_HK ) ){
		Sys->r_no_2 = 2 ;
		na_req( 3 ) ;
		fade_set( 0xff000000, 10, FADE_OUT ) ;
	}
}

/****************************************************************/
/*			A game's mode: into the game						*/
/****************************************************************/
void home_game_start( void )
{
	PLAYER_WORK *pl_w ;
	Sint8 i ;

	if( fade_cnt() ) return ;
	Sys->r_no_0 = 2 ;
	Sys->r_no_1 = 0 ;
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
	Sys->cnt_2 = 0 ;
	Sys->cnt_3 = 0 ;
	Sys->game_status = 96 ;
	for( i = 0 ; i < 6 ; i ++ ){
		pl_w = &pl_work[i] ;
		memset( pl_w, 0, sizeof( PLAYER_WORK ) ) ;
		pl_w->pl_index = i ;
		entry_init( pl_w ) ;
	}
	if( Sys->entry_side & 1 ) pl_work[0].entry_routine_1 = ENTRY_PLAY ;
	if( Sys->entry_side & 2 ) pl_work[1].entry_routine_1 = ENTRY_PLAY ;
	pl_work[0].side_bit = 1 ;
	pl_work[1].side_bit = 2 ;
	stream_stop() ;
}

/****************************************************************/
/*			OPTION: its four items								*/
/****************************************************************/
void option_main( void )
{
	static void ( *option_jmp[] )( OPTION_WORK *ow ) = {
		option_game, option_key, option_adjust, option_exit, option_end
	} ;

	switch( Sys->r_no_3 ){
	case 0 :
		if( fade_cnt() ) return ;
		Sys->r_no_3 ++ ;
		Sys->cnt_0 = Sys->r_no_4 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		Sys->r_no_6 = 0 ;
		Sys->r_no_7 = 0 ;
		stereo_keep = conf_stereo ;
	case 1 :
		Work_chain_init( CHAIN_PIT ) ;
		Work_chain_init( CHAIN_FRONT ) ;
		dm0c_wall_paper( 1 ) ;
		headline_set( 1 ) ;
		headline_sub_set( 1 ) ;
		option_menu_set() ;
		Sys->r_no_3 ++ ;
		fade_set( 0xff000000, 10, FADE_IN ) ;
		disp_adjust_set() ;
		break ;
	case 2 :
		if( !fade_cnt() ) Sys->r_no_3 ++ ;
		break ;
	case 3 :
		if( decide_ck() ){
			Sys->r_no_3 ++ ;
			Sys->r_no_4 = Sys->cnt_0 ;
			goto fade ;
		} else if( cancel_ck() ){
			Sys->r_no_3 ++ ;
			Sys->r_no_4 = 3 ;
		fade :
			Sys->r_no_5 = 0 ;
			Sys->r_no_6 = 0 ;
			Sys->r_no_7 = 0 ;
			fade_set( 0xff000000, 10, FADE_OUT ) ;
		} else {
			Sys->cnt_0 = ud_select_loop( menu_sw_get( 3 ), Sys->cnt_0, 3 ) ;
		}
		break ;
	case 4 :
		option_jmp[Sys->r_no_4]( &option_w ) ;
		break ;
	}
}

/****************************************************************/
/*			Back to the mode menu								*/
/****************************************************************/
void option_return( void )
{
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 0 ;
	fade_set( 0xff000000, 10, FADE_OUT ) ;
}

/****************************************************************/
/*			OPTION's EXIT: the points, and the auto save		*/
/****************************************************************/
void option_exit( OPTION_WORK *ow )
{
	int ret ;

	menu_sw_get( 3 ) ;
	switch( Sys->r_no_6 ){
	case 0 :
		if( vms_work.file_flag != 1 ){
			Sys->r_no_4 = 4 ;
			Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
			if( vms_work.d_point ) d_point_get() ;
			if( vms_work.v_point ) v_point_get() ;
			break ;
		}
		Sys->r_no_6 ++ ;
		Sys->r_no_7 = 0 ;
		work_init() ;
		dm0c_wall_paper( 9 ) ;
		Sys->cnt_0 = 120 ;
		vms_work.card_task_step[0][0] = vms_work.card_task_step[0][1] = 0 ;
		vms_work.card_task_step[1][0] = vms_work.card_task_step[1][1] = 0 ;
		if( vms_work.d_point && vms_work.v_point ){
			vms_work.vm_msg[0] = 3 ;
			dm0c_vm_msg_set() ;
			vms_work.vm_msg[1] = 1 ;
			dm0c_vm_win_set( vms_work.vm_msg[1] ) ;
			fade_set( 0xff000000, 10, FADE_IN ) ;
		} else if( vms_work.d_point ){
			vms_work.vm_msg[0] = 1 ;
			goto msg ;
		} else if( vms_work.v_point ){
			vms_work.vm_msg[0] = 2 ;
		msg :
			dm0c_vm_msg_set() ;
			vms_work.vm_msg[1] = 1 ;
			dm0c_vm_win_set( vms_work.vm_msg[1] ) ;
			fade_set( 0xff000000, 10, FADE_IN ) ;
			break ;
		} else {
			Sys->cnt_0 = 1 ;
			fade_set( 0xff000000, 10, FADE_IN ) ;
		}
		break ;
	case 1 :
		if( !fade_cnt() ) Sys->r_no_6 ++ ;
		break ;
	case 2 :
		if( cancel_ck() ) Sys->cnt_0 = 1 ;
		if( Sys->cnt_0 -- == 0 ){
			Sys->r_no_6 ++ ;
			vms_work.vm_msg[0] = 4 ;
			dm0c_vm_msg_set() ;
			vms_work.vm_msg[1] = 2 ;
			dm0c_vm_win_set( vms_work.vm_msg[1] ) ;
			if( vms_work.d_point ) d_point_get() ;
			if( vms_work.v_point ) v_point_get() ;
		}
		return ;
	case 3 :
		ret = vms_task_save_all( vms_work.file_port, 0 ) ;
		if( ret == 2 ) return ;
		if( ret == 1 ){
			Sys->r_no_6 = 4 ;
			Sys->cnt_0 = 60 ;
			vms_work.vm_msg[0] = 5 ;
			dm0c_vm_msg_set() ;
		} else if( ret == 0 ){
			Sys->r_no_6 = 5 ;
			vms_work.vm_msg[0] = 6 ;
			dm0c_vm_msg_set() ;
		} else if( ret == 3 ){
			Sys->r_no_6 = 5 ;
			vms_work.vm_msg[0] = 7 ;
			dm0c_vm_msg_set() ;
		}
		return ;
	case 4 :
		if( decide_cancel_ck() ) Sys->cnt_0 = 1 ;
		if( Sys->cnt_0 -- == 0 ){
			Sys->r_no_6 = 6 ;
			fade_set( 0xff000000, 10, FADE_OUT ) ;
		}
		break ;
	case 5 :
		if( !decide_cancel_ck() ) break ;
		vms_work.file_flag = 0 ;
		Sys->r_no_6 = 6 ;
		fade_set( 0xff000000, 10, FADE_OUT ) ;
		break ;
	case 6 :
		if( !fade_cnt() ){
			Sys->r_no_4 = 4 ;
			Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
		}
		break ;
	}
}

/****************************************************************/
/*			GAME OPTION's lines									*/
/****************************************************************/
void opt_difficulty( OPTION_WORK *ow )
{
	conf_difficulty = lr_select( menu_sw_get( 3 ), conf_difficulty, 7, 2 ) ;
	ow->difficulty = conf_difficulty ;
}

void opt_time( OPTION_WORK *ow )
{
	conf_round_time = lr_select( menu_sw_get( 3 ), conf_round_time, 3, 2 ) ;
	ow->round_time = conf_round_time ;
}

void opt_damage( OPTION_WORK *ow )
{
	conf_damage_level = lr_select( menu_sw_get( 3 ), conf_damage_level, 3, 2 ) ;
	ow->damage_level = conf_damage_level ;
}

void opt_speed( OPTION_WORK *ow )
{
	conf_speed_fix = lr_select( menu_sw_get( 3 ), conf_speed_fix, 2, 2 ) ;
	ow->speed_fix = conf_speed_fix ;
}

void opt_sound( OPTION_WORK *ow )
{
	conf_stereo = lr_select( menu_sw_get( 3 ), conf_stereo, 1, 2 ) ;
	if( ow->stereo != conf_stereo ){
		if( conf_stereo ) stereo_set() ;
		else mono_set() ;
		ow->stereo = conf_stereo ;
	}
}

void opt_default( OPTION_WORK *ow )
{
	if( decide_ck() ) sys_set_init( 1 ) ;
}

void opt_exit( OPTION_WORK *ow )
{
	if( decide_ck() ) option_return() ;
}

/****************************************************************/
/*			GAME OPTION											*/
/****************************************************************/
void option_game( OPTION_WORK *ow )
{
	static void ( *option_game_jmp[] )( OPTION_WORK *ow ) = {
		opt_difficulty, opt_time, opt_damage, opt_speed, opt_sound, opt_default, opt_exit
	} ;
	Uint16 sw ;

	if( !Sys->r_no_5 ){
		Work_chain_init( CHAIN_PIT ) ;
		Work_chain_init( CHAIN_FRONT ) ;
		Sys->r_no_5 ++ ;
		Sys->cnt_0 = 0 ;
		dm0c_wall_paper( 1 ) ;
		headline_set( 0 ) ;
		headline_sub_set( 0 ) ;
		option_game_set() ;
		fade_set( 0xff000000, 10, FADE_IN ) ;
	} else if( Sys->r_no_5 == 1 ){
		if( !fade_cnt() ) Sys->r_no_5 ++ ;
	} else if( cancel_ck() ){
		option_return() ;
	} else {
		sw = menu_sw_get( 3 ) & KEY_LEVER ;
		if( sw == KEY_UP || sw == KEY_DOWN ){
			Sys->cnt_0 = ud_select_loop( menu_sw_get( 3 ), Sys->cnt_0, 6 ) ;
		} else {
			option_game_jmp[Sys->cnt_0]( ow ) ;
		}
	}
}

/****************************************************************/
/*			BUTTON CONFIG, both sides at once					*/
/****************************************************************/
void option_key( OPTION_WORK *ow )
{
	if( !Sys->r_no_5 ){
		Work_chain_init( CHAIN_PIT ) ;
		Work_chain_init( CHAIN_FRONT ) ;
		Sys->r_no_5 ++ ;
		Sys->option_cursor[0] = 0 ;
		Sys->option_cursor[1] = 0 ;
		Sys->cnt_3 = 0 ;
		Sys->cnt_0 = 0 ;
		dm0c_wall_paper( 1 ) ;
		headline_set( 2 ) ;
		headline_sub_set( 2 ) ;
		option_key_set() ;
		fade_set( 0xff000000, 10, FADE_IN ) ;
	} else if( Sys->r_no_5 == 1 ){
		if( !fade_cnt() ) Sys->r_no_5 ++ ;
	} else {
		if( ++ Sys->cnt_3 < 8 ) return ;
		else Sys->cnt_3 = 8 ;
		if( Sys->r_no_5 == 2 ){
			option_key_move( ow, 0 ) ;
			option_key_move( ow, 1 ) ;
		} else {
			option_return() ;
		}
	}
}

/****************************************************************/
/*			One side's button config							*/
/****************************************************************/
void option_key_move( OPTION_WORK *ow, Uint16 side )
{
	static Uint8 key_line_tbl[6] = { 0, 1, 2, 3, 4, 5 } ;
	Uint16 sw ;
	Uint16 key, new ;
	Uint16 i ;

	sw = menu_sw_get( 1 << side ) ;
	if( sw == KEY_UP || sw == KEY_DOWN ){
		Sys->option_cursor[side] = ud_select_loop( sw, Sys->option_cursor[side], 9 ) ;
		if( Sys->option_cursor[side] == 6 ) Sys->unk_72 = 0 ;
	} else if( sw == KEY_LEFT || sw == KEY_RIGHT ){
		if( Sys->option_cursor[side] < 6 ){
			i = key_line_tbl[Sys->option_cursor[side]] ;
			key = ow->key_config[side][i] ;
			new = lr_select( sw, ow->key_config[side][i], 11, 2 ) ;
			if( key != new ) ow->key_config[side][i] = new ;
		} else if( Sys->option_cursor[side] == 6 ){
			ow->vib_bit ^= ( 1 << side ) ;
			if( ow->vib_bit & ( 1 << side ) ) Vib_req( side, 8 ) ;
			na_req( 4 ) ;
		} else if( Sys->option_cursor[side] == 7 ){
			ow->com_time[side] ^= 1 ;
			na_req( 4 ) ;
		}
	} else if( home_menu_sw_ck( side ) ){
		if( Sys->option_cursor[side] == 8 ){
			for( i = 0 ; i < 6 ; i ++ ) ow->key_config[side][i] = i ;
			ow->com_time[side] = 0 ;
			ow->vib_bit &= ~( 1 << side ) ;
			na_req( 2 ) ;
		} else if( Sys->option_cursor[side] == 9 ){
			Sys->r_no_5 ++ ;
			na_req( 2 ) ;
		}
	} else if( sw_work[side].on & KEY_HK ){
		Sys->r_no_5 ++ ;
		na_req( 3 ) ;
	}
}

/****************************************************************/
/*			The screen moved, a dot at a time					*/
/****************************************************************/
void option_adjust_move( OPTION_WORK *ow )
{
	Uint16 sw ;

	sw = menu_sw_get( 3 ) ;
	if( sw & KEY_LEFT ){
		ow->adjust_x -- ;
		if( ow->adjust_x < -10.0f ) ow->adjust_x = -10.0f ;
		else na_req( 4 ) ;
	} else if( sw & KEY_RIGHT ){
		ow->adjust_x ++ ;
		if( ow->adjust_x > 10.0f ) ow->adjust_x = 10.0f ;
		else na_req( 4 ) ;
	}
	if( sw & KEY_UP ){
		ow->adjust_y -- ;
		if( ow->adjust_y < -10.0f ) ow->adjust_y = -10.0f ;
		else na_req( 4 ) ;
	} else if( sw & KEY_DOWN ){
		ow->adjust_y ++ ;
		if( ow->adjust_y > 10.0f ) ow->adjust_y = 10.0f ;
		else na_req( 4 ) ;
	}
}

/****************************************************************/
/*			SCREEN ADJUST										*/
/****************************************************************/
void option_adjust( OPTION_WORK *ow )
{
	Uint16 sw ;

	sw = menu_sw_get( 3 ) ;
	switch( Sys->r_no_5 ){
	case 0 :
		Work_chain_init( CHAIN_PIT ) ;
		Work_chain_init( CHAIN_FRONT ) ;
		Sys->r_no_5 ++ ;
		Sys->cnt_3 = 0 ;
		Sys->option_cursor[0] = 0 ;
		Sys->cnt_0 = 0 ;
		adjust_x_keep = ow->adjust_x ;
		adjust_y_keep = ow->adjust_y ;
		screen_keep = ow->adjust_size ;
		option_adjust_set() ;
		disp_adjust_clear() ;
		fade_set( 0xff000000, 10, FADE_IN ) ;
		break ;
	case 1 :
		if( fade_cnt() ) return ;
		if( ++ Sys->cnt_3 >= 8 ){
			Sys->r_no_5 ++ ;
			Sys->cnt_3 = 8 ;
		}
		break ;
	case 2 :
		Sys->cnt_0 = ud_select_loop( sw, Sys->cnt_0, 2 ) ;
		if( decide_ck() ) Sys->r_no_5 = 3 ;
		else if( cancel_ck() ) Sys->r_no_5 = 4 ;
		break ;
	case 3 :
		if( Sys->cnt_0 == 2 ) Sys->r_no_5 = 4 ;
		else if( Sys->cnt_0 == 1 ){
			Sys->r_no_5 = 2 ;
			sys_set_init( 4 ) ;
		} else if( cancel_ck() ) Sys->r_no_5 = 2 ;
		else if( Sys->cnt_0 == 0 ) option_adjust_move( ow ) ;
		break ;
	case 4 :
		option_return() ;
		break ;
	}
}

/****************************************************************/
/*			Leaving OPTION: the sound output to the console		*/
/****************************************************************/
void option_end( OPTION_WORK *ow )
{
	Sint32 mode ;

	if( fade_cnt() ) return ;
	fade_set( 0xff000000, 10, FADE_IN ) ;
	if( conf_stereo ) mode = SYD_CFG_STEREO ;
	else mode = SYD_CFG_MONO ;
	syCfgSetSoundMode( mode ) ;
	Work_chain_init( CHAIN_PIT ) ;
	Work_chain_init( CHAIN_FRONT ) ;
	Sys->r_no_1 = 1 ;
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	home_menu_set() ;
	dm0c_wall_paper( 0 ) ;
}

/****************************************************************/
/*			A value moved by left and right: mode 1 stops it at	*/
/*			the ends, where it would go round; mode 2 sounds it	*/
/****************************************************************/
int lr_select( Uint16 sw, int no, int max, int mode )
{
	int stop, se, lever ;

	lever = sw & KEY_LEVER ;
	stop = mode & 1 ;
	se = mode & 2 ;
	if( lever == KEY_LEFT ){
		no -- ;
		if( stop ){
			if( no < 0 ) no = 0 ;
			else na_req( se ? 4 : 1 ) ;
		} else {
			if( no < 0 ) no = max ;
			na_req( se ? 4 : 1 ) ;
		}
	}
	if( lever == KEY_RIGHT ){
		no ++ ;
		if( stop ){
			if( no > max ) no = max ;
			else na_req( se ? 4 : 1 ) ;
		} else {
			if( no > max ) no = 0 ;
			na_req( se ? 4 : 1 ) ;
		}
	}
	if( 0 ){ na_req( 1 ) ; na_req( 4 ) ; }	/* left out of the build */
	return no ;
}

int lr_select_loop( Uint16 sw, int no, int max )
{
	return lr_select( sw, no, max, 0 ) ;
}

int lr_select_stop( Uint16 sw, int no, int max )
{
	return lr_select( sw, no, max, 1 ) ;
}

/****************************************************************/
/*			And by up and down									*/
/****************************************************************/
int ud_select( Uint16 sw, int no, int max, int mode )
{
	int stop, se, lever ;

	lever = sw & KEY_LEVER ;
	stop = mode & 1 ;
	se = mode & 2 ;
	if( lever == KEY_UP ){
		no -- ;
		if( stop ){
			if( no < 0 ) no = 0 ;
			else na_req( se ? 4 : 1 ) ;
		} else {
			if( no < 0 ) no = max ;
			na_req( se ? 4 : 1 ) ;
		}
	}
	if( lever == KEY_DOWN ){
		no ++ ;
		if( stop ){
			if( no > max ) no = max ;
			else na_req( se ? 4 : 1 ) ;
		} else {
			if( no > max ) no = 0 ;
			na_req( se ? 4 : 1 ) ;
		}
	}
	if( 0 ){ na_req( 1 ) ; na_req( 4 ) ; }	/* left out of the build */
	return no ;
}

int ud_select_loop( Uint16 sw, int no, int max )
{
	return ud_select( sw, no, max, 0 ) ;
}

int ud_select_stop( Uint16 sw, int no, int max )
{
	return ud_select( sw, no, max, 1 ) ;
}

/****************************************************************/
/*			The keys of the sides in side_bit: newly pressed,	*/
/*			and the lever's repeats								*/
/****************************************************************/
Uint16 menu_sw_get( Uint8 side_bit )
{
	Uint16 sw = 0 ;

	if( side_bit & 1 ) sw |= sw_work[0].on | ( sw_work[0].rep & KEY_LEVER ) ;
	if( side_bit & 2 ) sw |= sw_work[1].on | ( sw_work[1].rep & KEY_LEVER ) ;
	return sw ;
}

/****************************************************************/
/*			The same with the keyboard's						*/
/****************************************************************/
Uint16 menu_sw_kbd_get( Uint8 side_bit )
{
	Uint16 sw = 0 ;

	if( side_bit & 1 ) sw |= sw_work[0].on | ( sw_work[0].rep & KEY_LEVER ) ;
	if( side_bit & 2 ) sw |= sw_work[1].on | ( sw_work[1].rep & KEY_LEVER ) ;
	sw |= kbd_on | ( kbd_rep & KEY_LEVER ) ;
	return sw ;
}
