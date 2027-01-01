// Copyright (c) 2026 Mikhail Grushinskiy
// Linux build tool only. The portable reader only needs SQLite.
#include <sqlite3.h>
#include <tcd.h>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <optional>
#include <string>
#include <stdexcept>
#include <vector>

namespace {
void require(bool ok,const char* reason) { if (!ok) throw std::runtime_error(reason); }
struct Insert {
    sqlite3_stmt* s{};
    Insert(sqlite3* db,const char* sql) {
        require(sqlite3_prepare_v2(db,sql,-1,&s,nullptr)==SQLITE_OK,sqlite3_errmsg(db));
    }
    ~Insert(){ sqlite3_finalize(s); }
    void bind(int i,int n){ require(sqlite3_bind_int(s,i,n)==SQLITE_OK,"integer"); }
    void bind(int i,std::optional<int> n) {
        if (n) bind(i,*n);
        else require(sqlite3_bind_null(s,i)==SQLITE_OK,"missing correction");
    }
    void bind(int i,double n){ require(std::isfinite(n) && sqlite3_bind_double(s,i,n)==SQLITE_OK,"real"); }
    void bind(int i,const std::string& v){ require(sqlite3_bind_text(s,i,v.c_str(),-1,SQLITE_TRANSIENT)==SQLITE_OK,"text"); }
    void operator()(auto... values) {
        int i=0;
        (bind(++i,values),...);
        require(sqlite3_step(s)==SQLITE_DONE,sqlite3_errmsg(sqlite3_db_handle(s)));
        sqlite3_reset(s);
    }
};
int minutes(int t) { return 60*(t/100)+t%100; }
std::optional<int> slack(int t) {
    if (t==NULLSLACKOFFSET) return std::nullopt;
    return minutes(t);
}
void convert(sqlite3* db) {
    const auto h=get_tide_db_header();
    require(h.number_of_records==8064 && h.constituents==176 && h.start_year==1700 &&
            h.number_of_years==401,"Unexpected harmonics edition");
    require(sqlite3_exec(db,R"(
        BEGIN;
        PRAGMA user_version=1;
        CREATE TABLE stations(id INTEGER PRIMARY KEY,product,external,name,lon,lat,bin,depth,subordinate,reference);
        CREATE VIRTUAL TABLE bounds USING rtree_i32(id,x0,x1,y0,y1);
        CREATE TABLE harmonic_sites(id INTEGER PRIMARY KEY,base,datum,mean,ebb,flood,lo_time,hi_time,lo_add,hi_add,lo_mul,hi_mul,rise,fall);
        CREATE TABLE terms(base,c,amp,phase,PRIMARY KEY(base,c)) WITHOUT ROWID;
        CREATE TABLE annual(year,c,speed,equilibrium,factor,PRIMARY KEY(year,c)) WITHOUT ROWID;
    )",nullptr,nullptr,nullptr)==SQLITE_OK,"schema");
    Insert station(db,"INSERT INTO stations VALUES(?,?,?,?,?,?,?,NULL,?,?)");
    Insert bounds(db,"INSERT INTO bounds VALUES(?1,?2,?2,?3,?3)");
    Insert site(db,"INSERT INTO harmonic_sites VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?)");
    Insert term(db,"INSERT INTO terms VALUES(?,?,?,?)");
    Insert annual(db,"INSERT INTO annual VALUES(?,?,?,?,?)");
    for (int y=0;y<401;++y) for (int c=0;c<176;++c)
        annual(1700+y,c,get_speed(c),get_equilibrium(c,y),get_node_factor(c,y));
    TIDE_RECORD r{},base{};
    for (int i=0;i<8064;++i) {
        require(read_tide_record(i,&r)>=0 && std::string(get_restriction(r.restriction))=="Public domain" &&
                std::string(r.station_id_context)=="NOS","Unreviewed TCD record");
        const bool sub=r.header.record_type==2;
        const int parent=sub?r.header.reference_station:i;
        require(read_tide_record(parent,&base)>=0 && base.header.record_type==1 && base.zone_offset==0 &&
                base.level_units==r.level_units,"Invalid reference or UTC phase");
        const std::string unit=get_level_units(r.level_units);
        const bool flow=unit=="knots";
        require((flow || unit=="feet") && std::string(get_dir_units(r.direction_units))=="degrees true","units");
        const double scale=flow?1852./3600:.3048;
        std::string id=r.station_id;
        int bin=0;
        if (flow) {
            const auto sep=id.rfind('_');
            require(sep!=id.npos,"Missing bin");
            bin=std::stoi(id.substr(sep+1));
            id.resize(sep);
        }
        const int x=std::lround(r.header.longitude*1e7),y=std::lround(r.header.latitude*1e7);
        station(i,flow?5:4,id,r.header.name,x,y,bin,int(sub),sub?base.station_id:"");
        bounds(i,x,y);
        site(i,parent,get_datum(base.datum),scale*base.datum_offset,r.min_direction,r.max_direction,
             minutes(r.min_time_add),minutes(r.max_time_add),scale*r.min_level_add,scale*r.max_level_add,
             r.min_level_multiply?r.min_level_multiply:1.,r.max_level_multiply?r.max_level_multiply:1.,
             slack(r.flood_begins),slack(r.ebb_begins));
        if (!sub) for (int c=0;c<176;++c) if (r.amplitude[c]>0)
            term(i,c,r.amplitude[c]*scale,r.epoch[c]);
    }
    require(sqlite3_exec(db,"COMMIT",nullptr,nullptr,nullptr)==SQLITE_OK,"commit");
}
}
int main(int argc,char** argv) try {
    require(argc==3 && !std::filesystem::exists(argv[2]) && open_tide_db(argv[1]),"Expected TCD and new SQLite output");
    sqlite3* db{};
    require(sqlite3_open(argv[2],&db)==SQLITE_OK,"database");
    convert(db);
    close_tide_db();
    return sqlite3_close(db);
} catch (const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
