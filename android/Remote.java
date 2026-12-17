package org.example.rc4wd;

import android.app.*;
import android.bluetooth.*;
import android.content.*;
import android.content.pm.PackageManager;
import android.graphics.*;
import android.os.*;
import android.view.*;
import android.widget.*;
import java.io.*;
import java.nio.charset.StandardCharsets;
import java.util.*;


public final class Remote extends Activity {
    private static final UUID SPP = UUID.fromString("00001101-0000-1000-8000-00805F9B34FB");
    private static final String PERMISSION = "android.permission.BLUETOOTH_CONNECT";
    private static final int INK = 0xff0e1821, MINT = 0xff65e0bf;
    private final Handler ui = new Handler(Looper.getMainLooper());
    private volatile BluetoothSocket socket;
    private volatile long generation;
    private volatile boolean armed, connected;
    private volatile int throttle, turn;
    private volatile long uiAlive;
    private boolean requestArm;
    private TextView status, axes;
    private Button arm, link;
    private Stick stick;

    private TextView label(String text, int size, int color) {
        TextView v = new TextView(this);
        v.setText(text); v.setTextSize(size); v.setTextColor(color);
        v.setGravity(Gravity.CENTER); v.setPadding(0, 12, 0, 12);
        return v;
    }
    private Button button(String text, int color) {
        Button b = new Button(this);
        b.setText(text); b.setTextColor(INK); b.setBackgroundColor(color);
        b.setMinHeight((int)(54 * getResources().getDisplayMetrics().density));
        return b;
    }
    private final Runnable heartbeat = new Runnable() {
        public void run() {
            uiAlive = SystemClock.elapsedRealtime();
            axes.setText("Throttle  " + throttle + "      Steering  " + turn);
            ui.postDelayed(this, 50);
        }
    };

    @Override public void onCreate(Bundle state) {
        super.onCreate(state);
        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL); root.setBackgroundColor(INK);
        int p = (int)(18 * getResources().getDisplayMetrics().density);
        root.setPadding(p,p,p,p);
        root.addView(label("4WD   /   REMOTE", 23, Color.WHITE));
        status = label("Pair the module in Android settings", 15, MINT);
        root.addView(status);
        link = button("Choose paired device",0xffd4e0e6);
        link.setOnClickListener(new View.OnClickListener() {
            public void onClick(View v) { if(socket != null || connected) closeLink("Disconnected"); else choose(); }
        });
        root.addView(link);
        stick = new Stick(this);
        root.addView(stick, new LinearLayout.LayoutParams(-1,0,1));
        axes = label("", 15, Color.WHITE); root.addView(axes);
        arm = button("Arm at neutral", MINT);arm.setEnabled(false);
        arm.setOnClickListener(new View.OnClickListener(){
            public void onClick(View v) {
                if (!connected || armed) return;
                stick.reset(); queueArm(); arm.setEnabled(false);
                status.setText("Arm requested • drag to drive");
            }
        });
        root.addView(arm);
        root.addView(label("Release to coast  •  STOP to disarm", 14, 0xffadc0ce));
        Button stop = button("STOP",0xffff826d);
        stop.setOnClickListener(new View.OnClickListener(){
            public void onClick(View v) { disarm(); }
        });
        root.addView(stop);setContentView(root);
    }

    private synchronized void queueArm() {
        armed=true;
        requestArm=true;
    }
    private synchronized String nextFrame(long id) {
        if (generation!=id || !armed) return Frames.encode("STOP");
        if (requestArm) {
            requestArm=false;
            return Frames.encode("ARM");
        }
        return Frames.drive(throttle,turn);
    }
    private synchronized void disarm() {
        armed=false;requestArm=false;stick.reset();arm.setEnabled(connected);
        if(connected)status.setText("Connected • disarmed");
    }
    private void choose() {
        if (Build.VERSION.SDK_INT>=31 && checkSelfPermission(PERMISSION)!=PackageManager.PERMISSION_GRANTED) {
            requestPermissions(new String[]{PERMISSION},1);return;
        }
        try {
            BluetoothAdapter a = getSystemService(BluetoothManager.class).getAdapter();
            if(a==null || !a.isEnabled()){status.setText("Enable Bluetooth first");return;}
            final ArrayList<BluetoothDevice> devices=new ArrayList<>(a.getBondedDevices());
            if(devices.isEmpty()){status.setText("Pair the radio first");return;}
            String[] items=new String[devices.size()];
            for(int i=0;i<items.length;i++)items[i]=devices.get(i).getName()+"\n"+devices.get(i).getAddress();
            new AlertDialog.Builder(this).setTitle("Choose the car radio").setItems(items,new DialogInterface.OnClickListener(){
                public void onClick(DialogInterface dialog,int which){connect(devices.get(which));}
            }).show();
        } catch(SecurityException e){ status.setText("Bluetooth permission required"); }
    }
    @Override public void onRequestPermissionsResult(int code,String[] perms,int[] grants) {
        super.onRequestPermissionsResult(code,perms,grants);
        if(code==1 && grants.length>0 && grants[0]==PackageManager.PERMISSION_GRANTED) choose();
        else status.setText("Nearby devices access is required");
    }
    private void connect(BluetoothDevice device) {
        closeLink("Connecting…");
        final long id=generation;
        final BluetoothSocket s;
        try { s=device.createRfcommSocketToServiceRecord(SPP); }
        catch(IOException | SecurityException e){status.setText("Cannot open radio");return;}
        socket=s;link.setText("Disconnect");
        new Thread(new Runnable(){
            public void run(){
                try{
                    s.connect();
                    final OutputStream out=s.getOutputStream();
                    ui.post(new Runnable(){public void run(){
                        if(generation==id){connected=true;disarm();}
                    }});
                    while(generation==id){
                        long now=SystemClock.elapsedRealtime();
                        if(now-uiAlive>200)break;
                        String frame=nextFrame(id);
                        out.write(frame.getBytes(StandardCharsets.US_ASCII));
                        Thread.sleep(50);
                    }
                }catch(IOException | InterruptedException | SecurityException ignored){
                    // The receiver also expires its own command timer independently.
                }finally{
                    try{s.close();}catch(IOException ignored){}
                    ui.post(new Runnable(){public void run(){
                        if(generation==id)closeLink("Link closed • reconnect to arm");
                    }});
                }
            }
        },"car-radio").start();
    }
    private void closeLink(String message) {
        generation++;connected=false;disarm();
        BluetoothSocket old=socket;socket=null;
        if(old!=null)try{old.close();}catch(IOException ignored){}
        link.setText("Choose paired device");status.setText(message);
    }
    @Override protected void onResume(){super.onResume();heartbeat.run();}
    @Override protected void onPause(){
        ui.removeCallbacks(heartbeat);closeLink("Disconnected • control paused");super.onPause();
    }
    @Override public void onWindowFocusChanged(boolean focus){
        super.onWindowFocusChanged(focus);
        if(!focus && stick!=null)disarm();
    }

    private final class Stick extends View {
        final Paint paint=new Paint(Paint.ANTI_ALIAS_FLAG);
        float x=0,y=0;
        boolean held=false;
        Stick(Context context){super(context);setContentDescription("Drag from centre to drive");}
        float radius(){return Math.max(1,Math.min(getWidth(),getHeight())*.38f);}
        void reset(){held=false;x=y=0;throttle=turn=0;invalidate();}
        @Override protected void onDraw(Canvas c){
            float r=radius();c.translate(getWidth()/2f,getHeight()/2f);
            paint.setColor(0xff192d3b);c.drawCircle(0,0,r,paint);
            paint.setColor(0xff415f71);paint.setStrokeWidth(3);
            c.drawLine(-r,0,r,0,paint);c.drawLine(0,-r,0,r,paint);
            paint.setStyle(Paint.Style.STROKE);c.drawCircle(0,0,r*.55f,paint);
            c.drawCircle(0,0,r,paint);paint.setStyle(Paint.Style.FILL);
            paint.setColor(armed?MINT:0xff8799a5);c.drawCircle(x*r,y*r,r*.18f,paint);
        }
        @Override public boolean onTouchEvent(MotionEvent e){
            int action=e.getActionMasked();
            if(!armed || e.getPointerCount()!=1 || action==MotionEvent.ACTION_CANCEL ||
               action==MotionEvent.ACTION_UP || action==MotionEvent.ACTION_OUTSIDE){reset();return true;}
            float a=(e.getX()-getWidth()/2f)/radius(),b=(e.getY()-getHeight()/2f)/radius();
            double length=Math.hypot(a,b);
            if(action==MotionEvent.ACTION_DOWN)held=length<=.28;
            if(!held)return true;
            x=(float)(a/Math.max(1,length));y=(float)(b/Math.max(1,length));
            throttle=length<.1?0:Math.round(-y*100); turn=length<.1?0:Math.round(x*100);
            invalidate();return true;
        }
    }
}
