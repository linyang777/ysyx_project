module pipe_led(
		input clk,
		input rst,
		output reg [15:0]led
	       );
reg [31:0]count;
always @(posedge clk)begin
	if(rst)begin
		led<=16'b1;
		count<=0;
	
	end else begin
		if(count>=300000)begin
			count<=32'b0;
			led<=16'b1;
		
		end else begin
			led<={led[14:0],led[15]};
			count<=count+1;
			end
		
		end
	end


endmodule

